#include <P2K_SDK_Base.h>
#include <P2K_C_Lib.h>
#include <P2K_C_Lib_Portable.h>
#include <P2K_SUAPI.h>
#include <P2K_DL_File_System.h>
#include <P2K_UIS_Ustring_Portable.h>

#include <P2K_EP3_Logger.h>
#include <P2K_EP3_APP_Viewer.h>

// TODO: Rework stubs like add EP3_EXTERNAL etc.

void EP3_API_Logger(const char *format, ...) {
	if (EMPTY_STR(format)) {
		return;
	}

	va_list args;
	va_start(args, format);

	char buffer[LOG_BUFFER_SIZE];
	vsnprintf(buffer, LOG_BUFFER_SIZE, format, args);
	buffer[LOG_BUFFER_SIZE - 1] = ASCII_NULL;

	va_end(args);

	fprintf(stderr, "%s", buffer);
}

void EP3_API_Logger_Unicode(const char *format, const WCHAR *message) {
	char buffer[LOG_BUFFER_SIZE];
	PORTABLE_u_utoa(message, buffer);
	EP3_API_Logger(format, buffer);
}

STATUS EP3_API_View(const char *title, const char *format, ...) {
	if (EMPTY_STR(format) || EMPTY_STR(title)) {
		return RESULT_FAIL;
	}

	char title_buffer[VIEWER_TITLE_MAX_LENGTH];
	PORTABLE_strncpy(title_buffer, title, VIEWER_TITLE_MAX_LENGTH);
	title_buffer[VIEWER_TITLE_MAX_LENGTH - 1] = ASCII_NULL;

	char message_buffer[VIEWER_MESSAGE_MAX_LENGTH];

	va_list args;
	va_start(args, format);

	PORTABLE_TINY_vsnprintf(message_buffer, VIEWER_MESSAGE_MAX_LENGTH, format, args);
	message_buffer[VIEWER_MESSAGE_MAX_LENGTH - 1] = ASCII_NULL;

	fprintf(stderr, "%s %s", title_buffer, message_buffer);

	return RESULT_OK;
}

void *suAllocMem(SU_SIZE buffer_size, SU_RET_STATUS *error_ptr) {
	void *buffer = malloc(buffer_size);
	if (buffer == NULL) {
		*error_ptr = SU_EFULL;
	} else {
		*error_ptr = SU_OK;
	}
	return buffer;
}

void suFreeMem(void *buffer_ptr) {
	free(buffer_ptr);
}

UINT32 suFindName(const char *name, SU_TIME timeout, SU_RET_STATUS *err) {
	UNUSED(name);
	UNUSED(timeout);

	*err = SU_OK;

	return 0x00000000;
}

#define MAX_GLOBAL_FILES                                   (64)

static FILE *g_files[MAX_GLOBAL_FILES];
static DL_FS_HANDLE_T g_files_cursor = 0x0000;

DL_FS_SIZE_T DL_FsSGetFileSize(const WCHAR *file_uri, const DL_FS_OWNER_T owner_id) {
	UNUSED(owner_id);

	char uri[DL_FS_MAX_URI_NAME_LENGTH];

	PORTABLE_u_utoa(file_uri, uri);

	FILE *fp = fopen(uri, "rb");
	if (fp == NULL) {
		return 0UL;
	}

	if (fseek(fp, 0, SEEK_END) != 0) {
		fclose(fp);
		return 0UL;
	}

	const long size = ftell(fp);
	fclose(fp);
	return size;
}

DL_FS_HANDLE_T DL_FsOpenFile(const WCHAR *file_uri, const DL_FS_OPEN_MODE_T open_mode, const DL_FS_OWNER_T owner_id) {
	UNUSED(owner_id);

	char uri[DL_FS_MAX_URI_NAME_LENGTH];
	PORTABLE_u_utoa(file_uri, uri);

	const char *mode;

	switch (open_mode) {
		default:
		case DL_FS_READ_MODE:
			mode = "rb"; break;
		case DL_FS_WRITE_MODE:
			mode = "wb"; break;
		case DL_FS_WRITE_EXIST_MODE:
			mode = "wbx"; break;
		case DL_FS_APPEND_MODE:
			mode = "ab"; break;
		case DL_FS_READ_PLUS_MODE:
			mode = "r+b"; break;
		case DL_FS_WRITE_PLUS_MODE:
			mode = "w+b"; break;
		case DL_FS_WRITE_EXIST_PLUS_MODE:
			mode = "w+bx"; break;
		case DL_FS_APPEND_PLUS_MODE:
			mode = "a+b"; break;
	}

	FILE *fp = fopen(uri, mode);
	if (fp == NULL) {
		return DL_FS_HANDLE_INVALID;
	}

	g_files_cursor++;
	if (g_files_cursor >= MAX_GLOBAL_FILES) {
		g_files_cursor = 0x0000;
	}

	g_files[g_files_cursor] = fp;

	return g_files_cursor;
}

DL_FS_RESULT_T DL_FsCloseFile(const DL_FS_HANDLE_T file_handle) {
	if (g_files[g_files_cursor]) {
		if (!fclose(g_files[file_handle])) {
			return DL_FS_RESULT_FAIL;
		}
		g_files[file_handle] = NULL;
	}
	return DL_FS_RESULT_SUCCESS;
}

DL_FS_RESULT_T DL_FsReadFile(
	void *                             buffer,
	DL_FS_SIZE_T                       element_size,
	DL_FS_COUNT_T                      count,
	DL_FS_HANDLE_T                     file_handle,
	DL_FS_COUNT_T *                    elements_read
) {
	const size_t elements = fread(buffer, element_size, count, g_files[file_handle]);
	if (elements != count) {
		*elements_read = 0x00000000;
		return DL_FS_RESULT_FAIL;
	}

	*elements_read = elements;
	return DL_FS_RESULT_SUCCESS;
}
