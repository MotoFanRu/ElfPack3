#include <P2K_SDK_Base.h>
#include <P2K_UIS_Ustring_Portable.h>
#include <P2K_DL_File_System.h>

#include <P2K_Logger.h>

#include <P2K_EP3_Base.h>
#include <P2K_EP3_Memory.h>
#include <P2K_EP3_File_System.h>

EP3_INTERNAL EP3_STATUS_T FS_Check_Open_File(
	DL_FS_HANDLE_T *file_handle,
	DL_FS_SIZE_T *file_size,
	const DL_FS_OPEN_MODE_T open_mode,
	const BOOL error_on_small_and_non_exist_files,
	const WCHAR *file_path
) {
	P();

	if (IS_NULL(file_handle)) {
		P();
		return STATUS_FS_FAIL_ARGS_NULL;
	}
	*file_handle = DL_FS_HANDLE_INVALID;

	if (IS_NULL(file_size)) {
		P();
		return STATUS_FS_FAIL_ARGS_NULL;
	}
	*file_size = (DL_FS_SIZE_T) 0UL;

	if (IS_EMPTY_STR(file_path)) {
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
	if (error_on_small_and_non_exist_files) {
		if (local_file_size < FS_FILE_SIZE_TOO_SMALL) {
			D("[E3 FS E]: %s\n", "File not exist or too small.");
			DU("[E3 FS E]:  file_path=%s\n", file_path);
			D("[E3 FS E]:  file_size=%d\n", local_file_size);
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

EP3_EXTERNAL EP3_STATUS_T FS_Load_Binary_File(LOAD_ARGS_T *args) {
	P();

	if (IS_NULL(args)) {
		P();
		return STATUS_FS_FAIL_ARGS_NULL;
	}

	args->save_addr = NULL_ADDR;
	args->load_size = 0UL;

	if (
		(args->load_mode != LOAD_MODE_NONE)  &&
		(args->load_mode != LOAD_MODE_ALLOC) &&
		(args->load_mode != LOAD_MODE_CLONE)
	) {
		P();
		return STATUS_FS_FAIL_ARGS_WRONG;
	}

	/*
	 * EXL, 15-Nov-2026:
	 *
	 * Если аллокация не нужна, проверим корректность фиксированного адреса для загрузки.
	 */
	if (args->load_mode != LOAD_MODE_ALLOC) {
		/*
		 * EXL, 15-Nov-2026:
		 *
		 * Мы не можем записать что-то в NULL-адрес.
		 */
		if (IS_NULL_ADDR(args->load_addr)) {
			P();
			return STATUS_FS_FAIL_ARGS_WRONG;
		}

		/*
		 * EXL, 15-Nov-2026:
		 *
		 * Мы не можем исполнить что-то с адреса, который не выровнен.
		 */
		if (IS_NOT_ZERO(args->load_addr & (ADDR) 3)) {
			P();
			return STATUS_FS_FAIL_ADDR_UNALIGNED;
		}
	}

	DL_FS_HANDLE_T file_handle;
	const EP3_STATUS_T ret_open =
		FS_Check_Open_File(&file_handle, &args->load_size, DL_FS_READ_MODE, TRUE, args->fpath);
	if (ret_open != STATUS_FS_OK) {
		return ret_open;
	}

	if (args->load_mode == LOAD_MODE_ALLOC) {
		args->load_addr = (ADDR) MEM_Alloc(args->load_size);
		if (IS_NULL_ADDR(args->load_addr)) {
			D("[E3 FS E]: Failed to allocate %d bytes!\n", args->load_size);
			DL_FsCloseFile(file_handle);
			return STATUS_FS_FAIL_FILE_CANT_ALLOCATE;
		}

		/*
		 * EXL, 15-Nov-2026:
		 *
		 * Так как было исследовано и установлено, что все используемые
		 * аллокаторы возвращают выровненные по 4 байта адреса,
		 * дополнительные манипуляции с аллоцирование большего
		 * объёма (size + 4) и последующим выравниванием памяти не требуются.
		 *
		 *  args->load_mode = (args->load_mode + ((ADDR) 3)) & ~((ADDR) 3);
		 *
		 *  Однако проверку на то что адрес выданный аллокатором выровнен
		 *  всё-таки следует выполнить. Ошибка лучше исключения процессора.
		 */
		if (IS_NOT_ZERO(args->load_addr & (ADDR) 3)) {
			P();
			D("[E3 FS E]: %s\n", "Address unaligned!");
			D("[E3 FS E]:  load_addr=" PRI_ADDR "\n", (ADDR) args->load_addr);
			MEM_Free((void *) args->load_addr);
			args->load_addr = NULL_ADDR;
			DL_FsCloseFile(file_handle);
			return STATUS_FS_FAIL_ADDR_UNALIGNED;
		}

		D("[E3 FS D]: %s\n", "Memory allocated!");
	}

	/*
	 * EXL, 15-Nov-2026:
	 *
	 * Скопируем и сохраним оригинальный блок памяти по адресу, если это нужно.
	 */
	if (args->load_mode == LOAD_MODE_CLONE) {
		const ADDR cloned = (ADDR) MEM_Clone((void *) args->load_addr, args->load_size);
		if (IS_NULL_ADDR(cloned)) {
			P();
			DL_FsCloseFile(file_handle);
			return STATUS_FS_FAIL_FILE_CANT_CLONE_MEMORY;
		}
		args->save_addr = cloned;

		D("[E3 FS D]: %s\n", "Memory cloned!");
	}

	/*
	 * EXL, 15-Nov-2026:
	 *
	 * Прочитаем файл и загрузим его внутрь выделенной памяти.
	 */
	DL_FS_COUNT_T elements_read;
	const DL_FS_RESULT_T ret_read =
		DL_FsReadFile((void *) args->load_addr, args->load_size, 1, file_handle, &elements_read);
	if (ret_read != DL_FS_RESULT_SUCCESS) {
		D("[E3 FS E]: %s\n", "Failed to read file into memory!");
	}
	if (elements_read != 1) {
		D("[E3 FS E]: %s\n", "Wrong elements count!");
	}
	if (ret_read != DL_FS_RESULT_SUCCESS || elements_read != 1) {
		P();
		if (args->load_mode == LOAD_MODE_CLONE) {
			MEM_Restore((void *) args->load_addr, (void *) args->save_addr, args->load_size);
			args->save_addr = NULL_ADDR;
		}
		if (args->load_mode == LOAD_MODE_ALLOC) {
			MEM_Free((void *) args->load_addr);
			args->load_addr = NULL_ADDR;
		}
		DL_FsCloseFile(file_handle);
		return STATUS_FS_FAIL_FILE_CANT_READ;
	}

	D("[E3 FS D]: %s\n", "File loaded to memory!");
	DU("[E3 FS D]:  fpath=%s\n", args->fpath);
	D("[E3 FS D]:  load_size=%d\n", args->load_size);
	D("[E3 FS D]:  load_addr=" PRI_ADDR "\n", (ADDR) args->load_addr);
	D("[E3 FS D]:  save_addr=" PRI_ADDR "\n", (ADDR) args->save_addr);
	DL_FsCloseFile(file_handle);

	return STATUS_FS_OK;
}

EP3_EXTERNAL EP3_STATUS_T FS_Find_Component(const char *file_name, WCHAR *out_path) {
	P();

	if (IS_NULL(out_path)) {
		P();
		return STATUS_FS_FAIL_ARGS_NULL;
	}
	if (IS_EMPTY_STR(file_name)) {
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
