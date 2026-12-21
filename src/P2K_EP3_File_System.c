#include <P2K_SDK_Base.h>
#include <P2K_DL_File_System.h>
#include <P2K_UIS_Ustring_Portable.h>

#include <P2K_Logger.h>

#include <P2K_EP3_Base.h>
#include <P2K_EP3_Args.h>
#include <P2K_EP3_Memory.h>
#include <P2K_EP3_Parser_Portable.h>
#include <P2K_EP3_File_System.h>

EP3_INTERNAL EP3_STATUS_T FS_Split_File_Path(WCHAR *fname, WCHAR *dpath, const WCHAR *fpath) {
	P();

	if (IS_NULL(fname) || IS_NULL(dpath)) {
		P();
		return STATUS_FST_FAIL_ARGS_NULL;
	}
	fname[0] = UNICODE_NULL;
	dpath[0] = UNICODE_NULL;

	if (IS_EMPTY_STR(fpath)) {
		P();
		return STATUS_FST_FAIL_ARGS_EMPTY;
	}
	const INT32 len = PORTABLE_u_strlen(fpath);
	if (len >= BSG_MAX_FILE_PATH_LENGTH) {
		P();
		return STATUS_FST_FAIL_FILE_PATH_LENGTH;
	}

	PORTABLE_Split_Path(fname, dpath, fpath);

	const INT32 fname_len = PORTABLE_u_strlen(fname);
	const INT32 dpath_len = PORTABLE_u_strlen(dpath);

	if ((fname_len >= BSG_MAX_FILE_NAME_LENGTH) || (dpath_len >= BSG_MAX_DIR_PATH_LENGTH)) {
		P();
		fname[0] = UNICODE_NULL;
		dpath[0] = UNICODE_NULL;

		if (fname_len >= BSG_MAX_FILE_NAME_LENGTH) {
			P();
			return STATUS_FST_FAIL_FILE_NAME_LENGTH;
		}
		if (dpath_len >= BSG_MAX_DIR_PATH_LENGTH) {
			P();
			return STATUS_FST_FAIL_DIR_PATH_LENGTH;
		}
	}

	return STATUS_FST_OK;
}

EP3_EXTERNAL EP3_STATUS_T FS_Check_Open_File(
	DL_FS_HANDLE_T *file_handle,
	DL_FS_SIZE_T *file_size,
	const DL_FS_SIZE_T min_size,
	const DL_FS_SIZE_T max_size,
	const DL_FS_OPEN_MODE_T open_mode,
	const WCHAR *file_path
) {
	if (IS_NULL(file_handle)) {
		P();
		return STATUS_FST_FAIL_ARGS_NULL;
	}
	*file_handle = DL_FS_HANDLE_INVALID;

	if (IS_NULL(file_size)) {
		P();
		return STATUS_FST_FAIL_ARGS_NULL;
	}
	*file_size = 0UL;

	if (!FS_Check_Path_Length(file_path)) {
		P();
		return STATUS_FST_FAIL_FILE_PATH_LENGTH;
	}

	/*
	 * EXL, 15-Nov-2026:
	 *
	 * Для проверки существования файла имеет смысл использовать функцию
	 * прошивки `DL_FsSGetFileSize()` вместо `DL_FsGetFileSize()` которая
	 * требует сначала открыть файл. Это позволит немного упростить код.
	 */
	const DL_FS_SIZE_T fs_size = DL_FsSGetFileSize(file_path, DL_FS_OWNER_RESERVED);

	if (min_size > 0) {
		if (fs_size < min_size) {
			D("[EP3 FST E]: %s\n", "Too small.");
			D("[EP3 FST E]:  file_size=%d\n", fs_size);
			DU("[EP3 FST E]:  file_path=%s\n", file_path);
			return STATUS_FST_FAIL_FILE_TOO_SMALL_OR_NOT_EXIST;
		}
	}
	if (max_size > 0) {
		if (fs_size > max_size) {
			D("[EP3 FST E]: %s\n", "Too large.");
			D("[EP3 FST E]:  file_size=%d\n", fs_size);
			DU("[EP3 FST E]:  file_path=%s\n", file_path);
			return STATUS_FST_FAIL_FILE_TOO_LARGE;
		}
	}
	*file_size = fs_size;

	/*
	 * EXL, 15-Nov-2026:
	 *
	 * Пробуем открыть файлик для последующего чтения.
	 */
	const DL_FS_HANDLE_T fs_handle = DL_FsOpenFile(file_path, open_mode, DL_FS_OWNER_RESERVED);
	if (fs_handle == DL_FS_HANDLE_INVALID) {
		*file_size = (DL_FS_SIZE_T) 0UL;
		D("[EP3 FST E]: %s\n", "Cannot open.");
		D("[EP3 FST E]:  file_handle=0x%04X\n", fs_handle);
		DU("[EP3 FST E]:  file_path=%s\n", file_path);
		return STATUS_FST_FAIL_FILE_CANT_OPEN;
	}

	*file_handle = fs_handle;

	return STATUS_FST_OK;
}

EP3_EXTERNAL BOOL FS_Check_Path_Length(const WCHAR *path) {
	P();

	if (IS_EMPTY_STR(path)) {
		P();
		return FALSE;
	}

	/*
	 * EXL, 15-Nov-2026:
	 *
	 * Проверим корректность длины пути. Лучше не использовать
	 * полную длину и чуть её ограничить, поскольку некоторые
	 * функции могут добавлять к пути как минимум пять
	 * символов по типу .cfg\0
	 */
	const INT32 length = PORTABLE_u_strlen(path);
	if (length >= (BSG_MAX_FILE_PATH_LENGTH - 5)) {
		P();
		return FALSE;
	}

	return TRUE;
}

EP3_EXTERNAL EP3_STATUS_T FS_Load_Binary_File(LOAD_ARGS_T *args) {
	P();

	if (IS_NULL(args)) {
		P();
		return STATUS_FST_FAIL_ARGS_NULL;
	}
	if (IS_EMPTY_STR(args->fpath)) {
		P();
		return STATUS_FST_FAIL_ARGS_EMPTY;
	}
	EP3_STATUS_T ret_status = FS_Split_File_Path(args->fname, args->dpath, args->fpath);
	if (ret_status != STATUS_FST_OK) {
		P();
		return ret_status;
	}

	args->save_addr = NULL_ADDR;
	args->load_size = 0UL;

	if (
		(args->load_mode != LOAD_MODE_NONE)  &&
		(args->load_mode != LOAD_MODE_ALLOC) &&
		(args->load_mode != LOAD_MODE_CLONE)
	) {
		P();
		return STATUS_FST_FAIL_ARGS_WRONG;
	}

	/*
	 * EXL, 15-Nov-2026:
	 *
	 * Если аллокация не нужна, проверим корректность фиксированного адреса для загрузки.
	 */
	if (args->load_mode != LOAD_MODE_ALLOC) {
		P();

		/*
		 * EXL, 15-Nov-2026:
		 *
		 * Мы не можем записать что-то в NULL-адрес.
		 */
		if (IS_NULL_ADDR(args->load_addr)) {
			P();
			return STATUS_FST_FAIL_ARGS_WRONG;
		}

		/*
		 * EXL, 15-Nov-2026:
		 *
		 * Мы не можем исполнить что-то с адреса, который не выровнен.
		 */
		if (IS_NOT_ZERO(args->load_addr & (ADDR) 3)) {
			P();
			return STATUS_FST_FAIL_ADDR_UNALIGNED;
		}
	}

	/*
	 * EXL, 15-Nov-2026:
	 *
	 * Откроем файл на чтение и проверим его существование и минимальный адекватный размер.
	 */
	DL_FS_HANDLE_T file_handle;
	ret_status = FS_Check_Open_File(
		&file_handle, &args->load_size, args->min_size, args->max_size, DL_FS_READ_MODE, args->fpath
	);
	if (ret_status != STATUS_FST_OK) {
		P();
		return ret_status;
	}

	/*
	 * EXL, 15-Nov-2026:
	 *
	 * Если файл существует и нулевого размера, это ошибка.
	 */
	if (IS_ZERO(args->load_size)) {
		P();
		DL_FsCloseFile(file_handle);
		return STATUS_FST_FAIL_FILE_TOO_SMALL_OR_NOT_EXIST;
	}

	if (args->load_mode == LOAD_MODE_ALLOC) {
		P();

		args->load_addr = (ADDR) MEM_Alloc(args->load_size);
		if (IS_NULL_ADDR(args->load_addr)) {
			D("[EP3 FST E]: Cant allocate: %d\n", args->load_size);
			DL_FsCloseFile(file_handle);
			return STATUS_FST_FAIL_CANT_ALLOCATE;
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
			D("[EP3 FST E]: Address misaligned: " PRI_ADDR "\n", (ADDR) args->load_addr);
			MEM_Free((void *) args->load_addr);
			args->load_addr = NULL_ADDR;
			DL_FsCloseFile(file_handle);
			return STATUS_FST_FAIL_ADDR_UNALIGNED;
		}

		D("[EP3 FST D]: Allocated: %d\n", args->load_size);
	}

	/*
	 * EXL, 15-Nov-2026:
	 *
	 * Скопируем и сохраним оригинальный блок памяти по адресу, если это нужно.
	 */
	if (args->load_mode == LOAD_MODE_CLONE) {
		P();

		const ADDR cloned = (ADDR) MEM_Clone((void *) args->load_addr, args->load_size);
		if (IS_NULL_ADDR(cloned)) {
			P();
			DL_FsCloseFile(file_handle);
			return STATUS_FST_FAIL_FILE_CANT_CLONE_MEMORY;
		}
		args->save_addr = cloned;

		D("[EP3 FST D]: Cloned: %d\n", args->load_size);
	}

	/*
	 * EXL, 15-Nov-2026:
	 *
	 * Прочитаем файл и загрузим его внутрь выделенной памяти.
	 */
	DL_FS_COUNT_T elements_read;
	const DL_FS_RESULT_T fs_result =
		DL_FsReadFile((void *) args->load_addr, args->load_size, 1, file_handle, &elements_read);
	if (fs_result != DL_FS_RESULT_SUCCESS) {
		D("[EP3 FST E]: %s\n", "Failed to read file!");
	}
	if (elements_read != 1) {
		D("[EP3 FST E]: %s\n", "Wrong elements count!");
	}
	if ((fs_result != DL_FS_RESULT_SUCCESS) || (elements_read != 1)) {
		P();
		FS_Load_Free(args);
		DL_FsCloseFile(file_handle);
		return STATUS_FST_FAIL_FILE_CANT_READ;
	}

	D("[EP3 FST D]: %s\n", "Loaded!");
	DU("[EP3 FST D]:  fpath=%s\n", args->fpath);
	D("[EP3 FST D]:  load_size=%d\n", args->load_size);
	D("[EP3 FST D]:  load_addr=" PRI_ADDR "\n", (ADDR) args->load_addr);
	D("[EP3 FST D]:  save_addr=" PRI_ADDR "\n", (ADDR) args->save_addr);
	DL_FsCloseFile(file_handle);

	return STATUS_FST_OK;
}

EP3_EXTERNAL EP3_STATUS_T FS_Load_Text_File(LOAD_ARGS_T *args) {
	P();

	if (IS_NULL(args)) {
		P();
		return STATUS_FST_FAIL_ARGS_NULL;
	}
	if (IS_EMPTY_STR(args->fpath)) {
		P();
		return STATUS_FST_FAIL_ARGS_EMPTY;
	}
	EP3_STATUS_T ret_status = FS_Split_File_Path(args->fname, args->dpath, args->fpath);
	if (ret_status != STATUS_FST_OK) {
		P();
		return ret_status;
	}

	args->save_addr = NULL_ADDR;

	/*
	 * EXL, 15-Nov-2026:
	 *
	 * Для текстовых файлов поддерживается лишь один режим загрузки с аллокацией.
	 */
	if (args->load_mode != LOAD_MODE_ALLOC) {
		P();
		return STATUS_FST_FAIL_ARGS_WRONG;
	}

	/*
	 * EXL, 15-Nov-2026:
	 *
	 * Откроем файл на чтение и проверим его существование и минимальный адекватный размер.
	 */
	DL_FS_HANDLE_T file_handle;
	ret_status = FS_Check_Open_File(
		&file_handle, &args->load_size, args->min_size, args->max_size, DL_FS_READ_MODE, args->fpath
	);
	if (ret_status != STATUS_FST_OK) {
		P();
		return ret_status;
	}

	/*
	 * EXL, 15-Nov-2026:
	 *
	 * Если файл существует и нулевого размера, это ошибка.
	 */
	if (IS_ZERO(args->load_size)) {
		P();
		DL_FsCloseFile(file_handle);
		return STATUS_FST_FAIL_FILE_TOO_SMALL_OR_NOT_EXIST;
	}

	/*
	 * EXL, 15-Nov-2026:
	 *
	 * Добавляем дополнительные 4 байта чтобы в случае
	 * обрыва добавить корректные завершения строк.
	 */
	args->load_addr = (ADDR) MEM_Alloc(args->load_size + 4);
	if (IS_NULL_ADDR(args->load_addr)) {
		D("[EP3 FST E]: Cant allocate: %d\n", args->load_size + 4);
		DL_FsCloseFile(file_handle);
		return STATUS_FST_FAIL_CANT_ALLOCATE;
	}
	D("[EP3 FST D]: Allocated: %d\n", args->load_size + 4);

	/*
	 * EXL, 15-Nov-2026:
	 *
	 * Прочитаем файл и загрузим его внутрь выделенной памяти.
	 */
	DL_FS_COUNT_T elements_read;
	const DL_FS_RESULT_T ret_read =
		DL_FsReadFile((void *) args->load_addr, args->load_size, 1, file_handle, &elements_read);
	if (ret_read != DL_FS_RESULT_SUCCESS) {
		D("[EP3 FST E]: %s\n", "Failed to read file!");
	}
	if (elements_read != 1) {
		D("[EP3 FST E]: %s\n", "Wrong elements count!");
	}
	if ((ret_read != DL_FS_RESULT_SUCCESS) || (elements_read != 1)) {
		P();
		MEM_Free((void *) args->load_addr);
		args->load_addr = NULL_ADDR;
		DL_FsCloseFile(file_handle);
		return STATUS_FST_FAIL_FILE_CANT_READ;
	}

	/*
	 * EXL, 15-Nov-2026:
	 *
	 * Добавим перевод строки, если он по какой-то причине был утерян.
	 * Занулим дополнительные 4 байта для безопасной терминации строки.
	 * Обновим на всякий случай размер load_size на добавленный символ.
	 * Но следует помнить, что реальный размер текстового файла меньше.
	 */
	char *buf = (char *) args->load_addr;
	buf[args->load_size + 0] = ASCII_NULL;
	buf[args->load_size + 1] = ASCII_NULL;
	buf[args->load_size + 2] = ASCII_NULL;
	buf[args->load_size + 3] = ASCII_NULL;
	if (buf[args->load_size - 1] != '\n') {
		D("[EP3 FST W]: %s\n", "No CR|LF at end of file.");
		buf[args->load_size + 0] = '\n';
		args->load_size = args->load_size + 1;
	}

	D("[EP3 FST D]: %s\n", "Loaded!");
	DU("[EP3 FST D]:  fpath=%s\n", args->fpath);
	D("[EP3 FST D]:  load_size=%d\n", args->load_size);
	D("[EP3 FST D]:  load_addr=" PRI_ADDR "\n", (ADDR) args->load_addr);
	DL_FsCloseFile(file_handle);

	return STATUS_FST_OK;
}

EP3_EXTERNAL EP3_STATUS_T FS_Load_Free(LOAD_ARGS_T *args) {
	P();

	if (IS_NULL(args)) {
		P();
		return STATUS_FST_FAIL_ARGS_NULL;
	}

	if (args->load_mode == LOAD_MODE_NONE) {
		P();
		return STATUS_FST_OK;
	}

	if (IS_NULL_ADDR(args->load_addr)) {
		P();
		return STATUS_FST_FAIL_ARGS_WRONG;
	}
	if (IS_NULL_ADDR(args->save_addr) && (args->load_mode == LOAD_MODE_CLONE)) {
		P();
		return STATUS_FST_FAIL_ARGS_WRONG;
	}

	if (args->load_mode == LOAD_MODE_ALLOC) {
		MEM_Free((void *) args->load_addr);
		args->load_size = 0;
		args->load_addr = NULL_ADDR;
	} else if (args->load_mode == LOAD_MODE_CLONE) {
		MEM_Restore((void *) args->load_addr, (void *) args->save_addr, args->load_size);
		args->load_size = 0;
		args->save_addr = NULL_ADDR;
	}

	return STATUS_FST_OK;
}

EP3_EXTERNAL EP3_STATUS_T FS_Save_File(const WCHAR *file_path, const void *data, const SIZE_T size) {
	P();

	if (IS_EMPTY_STR(file_path)) {
		P();
		return STATUS_FST_FAIL_ARGS_EMPTY;
	}
	if (IS_NULL(data)) {
		P();
		return STATUS_FST_FAIL_ARGS_NULL;
	}
	if (IS_ZERO(size)) {
		P();
		return STATUS_FST_FAIL_ARGS_WRONG;
	}

	/*
	 * EXL, 15-Nov-2026:
	 *
	 * Откроем файл на запись.
	 */
	DL_FS_HANDLE_T file_handle;
	DL_FS_SIZE_T file_size;
	const EP3_STATUS_T ret_status = FS_Check_Open_File(
		&file_handle, &file_size, 0UL, 0UL, DL_FS_WRITE_MODE, file_path
	);
	if (ret_status != STATUS_FST_OK) {
		P();
		return ret_status;
	}

	/*
	 * EXL, 15-Nov-2026:
	 *
	 * Неважно какого размера будет файл, он всё равно перезапишется.
	 */
	UNUSED(file_size);

	/*
	 * EXL, 15-Nov-2026:
	 *
	 * Запишем в файл данные.
	 */
	DL_FS_COUNT_T elements_written;
	const DL_FS_RESULT_T fs_result =
		DL_FsWriteFile((void *) data, (DL_FS_SIZE_T) size, 1, file_handle, &elements_written);
	if (fs_result != DL_FS_RESULT_SUCCESS) {
		D("[EP3 FST E]: %s\n", "Failed to write file!");
	}
	if (elements_written != 1) {
		D("[EP3 FST E]: %s\n", "Wrong elements count!");
	}
	if ((fs_result != DL_FS_RESULT_SUCCESS) || (elements_written != 1)) {
		P();
		DL_FsCloseFile(file_handle);
		return STATUS_FST_FAIL_FILE_CANT_WRITE;
	}

	D("[EP3 FST D]: %s\n", "Saved!");
	DU("[EP3 FST D]:  file_path=%s\n", file_path);
	D("[EP3 FST D]:  size=%d\n", size);
	D("[EP3 FST D]:  data=" PRI_ADDR "\n", (ADDR) data);
	DL_FsCloseFile(file_handle);

	return STATUS_FST_OK;
}

EP3_EXTERNAL EP3_STATUS_T FS_Find_Resolver(
	WCHAR *found_path, const WCHAR *name,
	const WCHAR *const *paths, const UINT8 paths_cnt
) {
	P();

	if (IS_NULL(found_path)) {
		P();
		return STATUS_FST_FAIL_ARGS_NULL;
	}
	found_path[0] = UNICODE_NULL;

	if (IS_EMPTY_STR(name)) {
		P();
		return STATUS_FST_FAIL_ARGS_EMPTY;
	}

	if (IS_NULL(paths)) {
		P();
		return STATUS_FST_FAIL_ARGS_NULL;
	}

	if (IS_ZERO(paths_cnt)) {
		P();
		return STATUS_FST_FAIL_ARGS_WRONG;
	}

	const INT32 name_len = PORTABLE_u_strlen(name);
	if (name_len >= BSG_MAX_FILE_NAME_LENGTH) {
		P();
		return STATUS_FST_FAIL_FILE_NAME_LENGTH;
	}

	for (UINT32 i = 0; i < paths_cnt; ++i) {
		found_path[0] = UNICODE_NULL;

		if (IS_NULL(paths[i])) {
			P();
			continue;
		}

		DU("[EP3 FST D]: path=%s\n", paths[i]);
		DU("[EP3 FST D]: name=%s\n", name);

		const INT32 dir_len = PORTABLE_u_strlen(paths[i]);
		if (dir_len >= BSG_MAX_DIR_PATH_LENGTH) {
			P();
			return STATUS_FST_FAIL_DIR_PATH_LENGTH;
		}
		if (IS_ZERO(dir_len)) {
			P();
			if (DL_FsSGetFileSize(name, DL_FS_OWNER_RESERVED) > FS_FILE_SIZE_TOO_SMALL) {
				P();
				PORTABLE_u_strncat(found_path, name, name_len);

				DU("[EP3 FST D]: Found: %s\n", found_path);

				return STATUS_FST_OK;
			}
		} else {
			if ((dir_len + name_len) >= (BSG_MAX_FILE_PATH_LENGTH - 1)) {
				P();
				return STATUS_FST_FAIL_FILE_PATH_LENGTH;
			}
			PORTABLE_u_strncat(found_path, paths[i], dir_len);
			if (found_path[dir_len - 1] != L'/') {
				found_path[dir_len] = L'/';
				found_path[dir_len + 1] = UNICODE_NULL;
			}
			PORTABLE_u_strncat(found_path, name, name_len);

			if (DL_FsSGetFileSize(found_path, DL_FS_OWNER_RESERVED) > FS_FILE_SIZE_TOO_SMALL) {
				P();

				DU("[EP3 FST D]: Found: %s\n", found_path);

				return STATUS_FST_OK;
			}
		}
	}

	found_path[0] = UNICODE_NULL;

	return STATUS_FST_FAIL_FILE_NOT_FOUND;
}

EP3_EXTERNAL EP3_STATUS_T FS_Find_Component(LOAD_ARGS_T *args, const char *file_name) {
	P();

	if (IS_EMPTY_STR(file_name)) {
		P();
		return STATUS_FST_FAIL_ARGS_EMPTY;
	}
	if (IS_NULL(args)) {
		P();
		return STATUS_FST_FAIL_ARGS_NULL;
	}
	args->fpath[0] = UNICODE_NULL;

	int res;

	char out_path_str[BSG_MAX_FILE_PATH_LENGTH];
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
			res = snprintf(out_path_str, BSG_MAX_FILE_PATH_LENGTH, "/%s/%s", disks[i], file_name);
			if ((res >= 0) && (res < BSG_MAX_FILE_PATH_LENGTH)) {
				D("[EP3 FST D]: [1]: Trying: %s\n", out_path_str);
				PORTABLE_u_atou(out_path_str, args->fpath);
				if (DL_FsSGetFileSize(args->fpath, DL_FS_OWNER_RESERVED) > FS_FILE_SIZE_TOO_SMALL) {
					D("[EP3 FST D]: [1]:  Found: %s\n", out_path_str);
					const EP3_STATUS_T ret_status = FS_Split_File_Path(args->fname, args->dpath, args->fpath);
					if (ret_status != STATUS_FST_OK) {
						P();
						return ret_status;
					}
					return STATUS_FST_OK;
				}
			}

			/*
			 * EXL, 15-Nov-2026:
			 *
			 * Шаг 2: Проверка /disk/elf/ + file_name в цикле.
			 */
			res = snprintf(out_path_str, BSG_MAX_FILE_PATH_LENGTH, "/%s/elf/%s", disks[i], file_name);
			if ((res >= 0) && (res < BSG_MAX_FILE_PATH_LENGTH)) {
				D("[EP3 FST D]: [2]: Trying: %s\n", out_path_str);
				PORTABLE_u_atou(out_path_str, args->fpath);
				if (DL_FsSGetFileSize(args->fpath, DL_FS_OWNER_RESERVED) > FS_FILE_SIZE_TOO_SMALL) {
					D("[EP3 FST D]: [2]:  Found: %s\n", out_path_str);
					const EP3_STATUS_T ret_status = FS_Split_File_Path(args->fname, args->dpath, args->fpath);
					if (ret_status != STATUS_FST_OK) {
						P();
						return ret_status;
					}
					return STATUS_FST_OK;
				}
			}
		}
#endif /* FTR_DISKS_A || FTR_DISKS_AB || FTR_DISKS_ABC || FTR_DISKS_ALL */

	/*
	 * EXL, 15-Nov-2026:
	 *
	 * Шаг 3: Проверка file_name напрямую.
	 */
	res = snprintf(out_path_str, BSG_MAX_FILE_PATH_LENGTH, "%s", file_name);
	if ((res >= 0) && (res < BSG_MAX_FILE_PATH_LENGTH)) {
		D("[EP3 FST D]: [3]: Trying: %s\n", out_path_str);
		PORTABLE_u_atou(out_path_str, args->fpath);
		if (DL_FsSGetFileSize(args->fpath, DL_FS_OWNER_RESERVED) > FS_FILE_SIZE_TOO_SMALL) {
			D("[EP3 FST D]: [3]:  Found: %s\n", out_path_str);
			const EP3_STATUS_T ret_status = FS_Split_File_Path(args->fname, args->dpath, args->fpath);
			if (ret_status != STATUS_FST_OK) {
				P();
				return ret_status;
			}
			return STATUS_FST_OK;
		}
	}

	/*
	 * EXL, 15-Nov-2026:
	 *
	 * Шаг 4: Файл не найден. Очистка аргументов на выходе.
	 */
	args->fpath[0] = UNICODE_NULL;
	D("[EP3 FST D]: [4]: Not found: %s\n", file_name);
	return STATUS_FST_FAIL_FILE_TOO_SMALL_OR_NOT_EXIST;
}
