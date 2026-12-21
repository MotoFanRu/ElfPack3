#ifndef P2K_EP3_FILE_SYSTEM_H
#define P2K_EP3_FILE_SYSTEM_H

#include "P2K_SDK_Base.h"

#include "P2K_EP3_Base.h"
#include "P2K_EP3_Args.h"

#ifdef __cplusplus
extern "C" {
#endif /* __cplusplus */

#define FS_FILE_SIZE_TOO_SMALL                             (4)                 /* 4 bytes */
#define FS_FILE_SIZE_TOO_LARGE                             (0x1000000)         /* 16 MB   */

EP3_EXTERNAL EP3_STATUS_T FS_Check_Open_File(
	DL_FS_HANDLE_T *file_handle,
	DL_FS_SIZE_T *file_size,
	DL_FS_SIZE_T min_size,
	DL_FS_SIZE_T max_size,
	DL_FS_OPEN_MODE_T open_mode,
	const WCHAR *file_path
);

EP3_EXTERNAL BOOL FS_Check_Path_Length(const WCHAR *path);
EP3_EXTERNAL EP3_STATUS_T FS_Load_Binary_File(LOAD_ARGS_T *args);
EP3_EXTERNAL EP3_STATUS_T FS_Load_Text_File(LOAD_ARGS_T *args);
EP3_EXTERNAL EP3_STATUS_T FS_Load_Free(LOAD_ARGS_T *args);
EP3_EXTERNAL EP3_STATUS_T FS_Save_File(const WCHAR *file_path, const void *data, SIZE_T size);

/*
 * EXL, 15-Nov-2026:
 *
 * Функция поиска внутренних компонентов проекта по файловой системе телефона.
 * Диски задаются с помощью предопределённых на этапе компиляции макросов:
 *     NONE (нет определений) - Плоская файловая система.
 *     FTR_DISKS_A            - Только диск /a/.
 *     FTR_DISKS_AB           - Диски /b/, /a/.
 *     FTR_DISKS_ABC          - Диски /b/, /c/, /a/.
 *     FTR_DISKS_ALL          - Диски /b/, /c/, /e/, /g/, /a/.
 * Приоритет и порядок поиска на дисках задаётся в массиве `disks[]`.
 *
 * Функция принимает аргументом имя компонента `file_name` и указатель
 * на строку `out_path` в которую будет скопирован путь в случае успеха.
 * В случае если файл не будет найден в `out_path` будет `NULL`.
 *
 * Функция возвращает:
 *     RESULT_OK
 *     RESULT_FAIL_WRONG_ARG
 *     RESULT_FAIL_FILE_NOT_FOUND
 */
EP3_EXTERNAL EP3_STATUS_T FS_Find_Component(LOAD_ARGS_T *args, const char *file_name);

EP3_EXTERNAL EP3_STATUS_T FS_Find_Resolver(
	WCHAR *found_path, const WCHAR *name,
	const WCHAR *const *paths, UINT8 paths_cnt
);

#if defined(FTR_HOST_BUILD)

EP3_INTERNAL EP3_STATUS_T FS_Split_File_Path(WCHAR *fname, WCHAR *dpath, const WCHAR *fpath);

#endif /* FTR_HOST_BUILD */

#ifdef __cplusplus
}
#endif /* __cplusplus */

#endif /* !P2K_EP3_FILE_SYSTEM_H */
