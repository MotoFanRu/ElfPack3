#include <P2K_SDK_Base.h>
#include <P2K_C_Lib.h>
#include <P2K_UIS_Ustring.h>
#include <P2K_UIS_Ustring_Portable.h>
#include <P2K_DL_File_System.h>

#include <P2K_Logger.h>

#include <P2K_EP3_Base.h>
#include <P2K_EP3_Memory.h>
#include <P2K_EP3_File_System.h>

EP3_INTERNAL EP3_STATUS_T FS_Check_Open_File(
	DL_FS_HANDLE_T *file_handle,
	DL_FS_SIZE_T *file_size,
	const WCHAR *file_path,
	const DL_FS_OPEN_MODE_T open_mode,
	const BOOL return_on_small_non_exist_files
) {
	P();

	if (file_handle == NULL) {
		P();
		return STATUS_FS_FAIL_ARGS_NULL;
	}
	*file_handle = DL_FS_HANDLE_INVALID;

	if (file_size == NULL) {
		P();
		return STATUS_FS_FAIL_ARGS_NULL;
	}
	*file_size = (DL_FS_SIZE_T) 0UL;

	if (EMPTY_STR(file_path)) {
		P();
		return STATUS_FS_FAIL_ARGS_EMPTY;
	}

	/*
	 * EXL, 15-Nov-2026:
	 *
	 * Для проверки существования файла имеет смысл использовать функцию
	 * прошивки `DL_FsSGetFileSize()` вместо `DL_FsGetFileSize()` которая
	 * требует сначала открыть файл. Это позволит немного упростить код.
	 */
	const DL_FS_SIZE_T local_file_size = DL_FsSGetFileSize(file_path, DL_FS_OWNER_RESERVED);
	*file_size = local_file_size;
	if (return_on_small_non_exist_files) {
		if (local_file_size < FS_FILE_SIZE_TOO_SMALL) {
			D("[E3 FS E]: %s\n", "File not exist or too small.");
			DU("[E3 FS E]:  file_path=%s\n", file_path);
			D("[E3 FS E]:  file_size=%d\n", file_size);
			return STATUS_FS_FAIL_FILE_NOT_FOUND;
		}
	}

	/*
	 * EXL, 15-Nov-2026:
	 *
	 * Пробуем открыть файлик для последующего чтения.
	 */
	const DL_FS_HANDLE_T local_file_handle = DL_FsOpenFile(file_path, open_mode, DL_FS_OWNER_RESERVED);
	if (local_file_handle == DL_FS_HANDLE_INVALID) {
		D("[E3 FS E]: %s\n", "Cannot open file.");
		DU("[E3 FS E]:  file_path=%s\n", file_path);
		D("[E3 FS E]:  file_handle=0x%04X\n", local_file_handle);
		return STATUS_FS_FAIL_FILE_CANT_OPEN;
	}

	*file_handle = local_file_handle;

	return STATUS_FS_OK;
}

EP3_EXTERNAL EP3_STATUS_T FS_Read_Binary_File(
	ADDR *load_addr,
	ADDR *file_addr,
	ADDR *save_addr,
	UINT32 *load_size,
	UINT32 *file_size,
	const WCHAR *file_path,
	const BOOL need_memory_allocate,
	const BOOL need_memory_save
) {
	P();

	if (load_size == NULL) {
		P();
		return STATUS_FS_FAIL_ARGS_NULL;
	}
	*load_size = 0UL;

	if (file_size == NULL) {
		P();
		return STATUS_FS_FAIL_ARGS_NULL;
	}
	*file_size = 0UL;

	if (need_memory_allocate && need_memory_save) {
		P();
		return STATUS_FS_FAIL_ARGS_WRONG;
	}

	DL_FS_SIZE_T fsize;
	DL_FS_HANDLE_T file_handle;
	const EP3_STATUS_T file_open_status = FS_Check_Open_File(&file_handle, &fsize, file_path, DL_FS_READ_MODE, TRUE);
	if (file_open_status != STATUS_FS_OK) {
		return file_open_status;
	}
	*file_size = fsize;

	file_addr = load_addr;
	*load_size = fsize;
	if (need_memory_allocate) {
		/*
		 * EXL, 15-Nov-2026:
		 *
		 * На всякий случай к размеру загружаемого бинарного образа
		 * программы добавим 4 байта, чтобы адрес потом можно было
		 * безопасно его выровнять.
		 */
		const UINT32 lsize = fsize + 4;
		load_addr = (ADDR *) MEM_Alloc(lsize);
		if (load_addr == NULL) {
			D("[E3 FS E]: Failed to allocate %d bytes!\n", lsize);
			DL_FsCloseFile(file_handle);
			return STATUS_FS_FAIL_FILE_CANT_ALLOCATE;
		}

		/*
		 * EXL, 15-Nov-2026:
		 *
		 * Выравниваем адрес загрузки бинарного образа таким образом,
		 * чтобы он был кратен 4 байтам. Но при этом сохраняем
		 * оригинальный адрес, чтобы иметь возможность освободить память.
		 */
		file_addr = (ADDR *) (((ADDR) load_addr + 3) & ~3UL);
		*load_size = lsize;
	}

	/*
	 * EXL, 15-Nov-2026:
	 *
	 * Скопируем и сохраним оригинальный блок памяти по адресу, если это нужно.
	 */
	// BOOL memory_block_saved = FALSE;
	if (need_memory_save) {
		save_addr = MEM_Clone(load_addr, *load_size);
		if (save_addr == NULL) {
			P();
			DL_FsCloseFile(file_handle);
			return STATUS_FS_FAIL_FILE_CANT_CLONE_MEMORY;
		}
		D("[E3 FS D]: %s\n", "Memory cloned!");
		D("[E3 FS D]:  load_addr=" PRI_ADDR "\n", (ADDR) load_addr);
		D("[E3 FS D]:  save_addr=" PRI_ADDR "\n", (ADDR) save_addr);
		D("[E3 FS D]:  load_size=%d\n", *load_size);
	}

	/*
	 * EXL, 15-Nov-2026:
	 *
	 * Прочитаем файл и загрузим его внутрь выделенной памяти.
	 */
	DL_FS_COUNT_T elements_read;
	const DL_FS_RESULT_T fs_result = DL_FsReadFile((void *) file_addr, fsize, 1, file_handle, &elements_read);
	if (fs_result != DL_FS_RESULT_SUCCESS) {
		D("[E3 FS E]: %s\n", "Failed to read file into memory!");
		if (need_memory_allocate) {
			MEM_Free((void *) load_addr);
		}
		if (need_memory_save) {
			MEM_Restore((void *) load_addr, (void *) save_addr, *load_size);
		}
		DL_FsCloseFile(file_handle);
		return STATUS_FS_FAIL_FILE_CANT_READ;
	}
	if (elements_read != 1) {
		D("[E3 FS E]: %s\n", "Wrong elements count!");
		if (need_memory_allocate) {
			MEM_Free((void *) load_addr);
		}
		if (need_memory_save) {
			MEM_Restore((void *) load_addr, (void *) save_addr, *load_size);
		}
		DL_FsCloseFile(file_handle);
		return STATUS_FS_FAIL_FILE_CANT_READ;
	}
	D("[E3 FS D]: %s\n", "File loaded to memory!");
	DU("[E3 FS D]:  file_path=%s\n", file_path);
	D("[E3 FS D]:  load_size=%d\n", *load_size);
	D("[E3 FS D]:  file_size=%d\n", *file_size);
	D("[E3 FS D]:  load_addr=" PRI_ADDR "\n", (ADDR) load_addr);
	D("[E3 FS D]:  file_addr=" PRI_ADDR "\n", (ADDR) file_addr);
	DL_FsCloseFile(file_handle);

	return STATUS_FS_OK;
}

EP3_EXTERNAL EP3_STATUS_T FS_Find_Component(const char *file_name, WCHAR *out_path) {
	P();

	if (out_path == NULL) {
		P();
		return STATUS_FS_FAIL_ARGS_NULL;
	}
	if (EMPTY_STR(file_name)) {
		P();
		return STATUS_FS_FAIL_ARGS_EMPTY;
	}

	int res;

	char out_path_str[FS_COMPONENT_PATH_MAX];
	out_path[0] = UNICODE_NULL;
	out_path_str[0] = ASCII_NULL;

#if defined(FTR_DISKS_A)   || \
	defined(FTR_DISKS_AB)  || \
	defined(FTR_DISKS_ABC) || \
	defined(FTR_DISKS_ALL)
	/*
	 * EXL, 15-Nov-2026:
	 *
	 * NONE (нет определений)
	 *     Телефоны в которых плоская файловая система не имеют дисков.
	 *     Примеры: C330, C350, V60, V60i, T720i и др.
	 * FTR_DISKS_A
	 *     Телефоны в которых есть лишь один диск /a/ и нет карты памяти.
	 *     Примеры: C380, C650, V600 и др.
	 * FTR_DISKS_AB
	 *     Телефоны в которых есть диск /a/ и /b/ карта памяти.
	 *     Примеры: E398 и др.
	 * FTR_DISKS_ABC
	 *     Телефоны в которых есть диск /a/, /c/ и /b/ карта памяти.
	 *     Примеры: ROKR E1, SLVR L7 и др.
	 * FTR_DISKS_ALL
	 *     Телефоны в которых плоская файловая система не имеют дисков.
	 *     Примеры: RAZR V3x, KRZR K3 и др.
	 */
	#if defined(FTR_DISKS_A)
		const char *disks[] = { "a" };
	#elif defined(FTR_DISKS_AB)
		const char *disks[] = { "b", "a" };
	#elif defined(FTR_DISKS_ABC)
		const char *disks[] = { "b", "c", "a" };
	#elif defined(FTR_DISKS_ALL)
		const char *disks[] = { "b", "c", "e", "g", "a" };
	#endif

		for (UINT32 i = 0; i < ARRAY_SIZE(disks); ++i) {
			/*
			 * EXL, 15-Nov-2026:
			 *
			 * Шаг 1: Проверка /disk/ + file_name в цикле.
			 */
			res = snprintf(out_path_str, FS_COMPONENT_PATH_MAX, "/%s/%s", disks[i], file_name);
			if (res < FS_COMPONENT_PATH_MAX) {
				D("[E3 FS D]: [1]: Trying: %s\n", out_path_str);
				PORTABLE_u_atou(out_path_str, out_path);
				if (DL_FsSGetFileSize(out_path, DL_FS_OWNER_RESERVED) > 0) {
					D("[E3 FS D]: [1]:  Found: %s\n", out_path_str);
					return STATUS_FS_OK;
				}
			}

			/*
			 * EXL, 15-Nov-2026:
			 *
			 * Шаг 2: Проверка /disk/elf/ + file_name в цикле.
			 */
			res = snprintf(out_path_str, FS_COMPONENT_PATH_MAX, "/%s/elf/%s", disks[i], file_name);
			if (res < FS_COMPONENT_PATH_MAX) {
				D("[E3 FS D]: [2]: Trying: %s\n", out_path_str);
				PORTABLE_u_atou(out_path_str, out_path);
				if (DL_FsSGetFileSize(out_path, DL_FS_OWNER_RESERVED) > 0) {
					D("[E3 FS D]: [2]:  Found: %s\n", out_path_str);
					return STATUS_FS_OK;
				}
			}
		}
#endif /* FTR_DISKS_A || FTR_DISKS_AB || FTR_DISKS_ABC || FTR_DISKS_ALL */

	/*
	 * EXL, 15-Nov-2026:
	 *
	 * Шаг 3: Проверка file_name напрямую.
	 */
	res = snprintf(out_path_str, FS_COMPONENT_PATH_MAX, "%s", file_name);
	if (res < FS_COMPONENT_PATH_MAX) {
		D("[E3 FS D]: [3]: Trying: %s\n", out_path_str);
		PORTABLE_u_atou(out_path_str, out_path);
		if (DL_FsSGetFileSize(out_path, DL_FS_OWNER_RESERVED) > 0) {
			D("[E3 FS D]: [3]:  Found: %s\n", out_path_str);
			return STATUS_FS_OK;
		}
	}

	/*
	 * EXL, 15-Nov-2026:
	 *
	 * Шаг 4: Файл не найден. Очистка аргументов на выходе.
	 */
	out_path[0] = UNICODE_NULL;
	D("[E3 FS D]: [4]: Not found: %s\n", file_name);
	return STATUS_FS_FAIL_FILE_NOT_FOUND;
}
