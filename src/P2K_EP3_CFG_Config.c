#include <P2K_SDK_Base.h>
#include <P2K_C_Lib_Portable.h>
#include <P2K_DL_File_System.h>
#include <P2K_UIS_Ustring_Portable.h>

#include <P2K_Logger.h>

#include <P2K_EP3_Base.h>
#include <P2K_EP3_Text_Portable.h>
#include <P2K_EP3_CFG_Config.h>
#include <P2K_EP3_File_System.h>
#include <P2K_EP3_Memory.h>

EP3_INTERNAL BOOL CFG_Directive(const char *line) {
	if (IS_EMPTY_STR(line)) {
		return FALSE;
	}
	if (
		(line[0] == '#' ) ||
		(line[0] == ';' ) ||
		(line[0] == '\r') ||
		(line[0] == '\n') ||
		(line[0] == ' ' ) ||
		(line[0] == '\t')
	) {
		return FALSE;
	}
	return TRUE;
}

EP3_INTERNAL void CFG_Skip_Line_Spaces(const char **p) {
	while (
		(**p == ' ' ) ||
		(**p == '\t')
	) {
		(*p)++;
	}
}

EP3_INTERNAL UINT32 CFG_Read_Token(char *token, const char **p, const UINT32 max_len) {
	CFG_Skip_Line_Spaces(p);

	UINT32 i = 0;
	while (
		(**p != ASCII_NULL) &&
		(**p != ' '       ) &&
		(**p != '\t'      ) &&
		(**p != '\r'      ) &&
		(**p != '\n'      )
	) {
		if ((i + 1) < max_len) {
			token[i] = **p;
			i++;
		}
		(*p)++;
	}
	token[i] = ASCII_NULL;

	return i;
}

EP3_INTERNAL UINT32 CFG_Read_Token_With_Spaces(char *token, const char **p, const UINT32 max_len) {
	CFG_Skip_Line_Spaces(p);

	UINT32 i = 0;
	while (
		(**p != ASCII_NULL) &&
		(**p != '\r'      ) &&
		(**p != '\n'      )
	) {
		if ((i + 1) < max_len) {
			token[i] = **p;
			i++;
		}
		(*p)++;
	}
	token[i] = ASCII_NULL;

	return i;
}

EP3_INTERNAL UINT32 CFG_Read_Integer(const char **p) {
	const char *addr_s = "0x";

	char token[CFG_TOKEN_INT_MAX_LENGTH] = { ASCII_NULL };
	if (IS_ZERO(CFG_Read_Token(token, p, CFG_TOKEN_INT_MAX_LENGTH))) {
		return 0;
	}
	if (IS_ZERO(PORTABLE_strncmp(token, addr_s, CFG_TOKEN_ADDR_SUFFIX_LENGTH))) {
		return PORTABLE_HEX_To_UINT32(token + CFG_TOKEN_ADDR_SUFFIX_LENGTH);
	}
	return PORTABLE_DEC_To_UINT32(token);
}

EP3_INTERNAL EP3_STATUS_T CFG_Parse_Libpath(CFG_GEN_T *cfg, const char *p) {
	cfg->libpath_cnt = 0;

	char token_path[CFG_MAX_LIB_PATH_LENGTH] = { ASCII_NULL };
	if (IS_ZERO(CFG_Read_Token(token_path, &p, CFG_MAX_LIB_PATH_LENGTH))) {
		D("[EP3 CFG E]: %s\n", "The 'libpath' line without a path, skipped.");
		return RESULT_CFG_FAIL_AUTORUN_WITH_NO_PATH;
	}
	cfg->libpath_cnt = 1;
	PORTABLE_u_atou(token_path, cfg->libpath[0].path);
	D("[EP3 CFG I]: libpath %d: %s\n", cfg->libpath_cnt, token_path);

	if (IS_ZERO(CFG_Read_Token(token_path, &p, CFG_MAX_LIB_PATH_LENGTH))) {
		return RESULT_CFG_OK;
	}
	cfg->libpath_cnt = 2;
	PORTABLE_u_atou(token_path, cfg->libpath[1].path);
	D("[EP3 CFG I]: libpath %d: %s\n", cfg->libpath_cnt, token_path);

	if (IS_ZERO(CFG_Read_Token(token_path, &p, CFG_MAX_LIB_PATH_LENGTH))) {
		return RESULT_CFG_OK;
	}
	cfg->libpath_cnt = 3;
	PORTABLE_u_atou(token_path, cfg->libpath[2].path);
	D("[EP3 CFG I]: libpath %d: %s\n", cfg->libpath_cnt, token_path);

	return RESULT_CFG_OK;
}

EP3_INTERNAL EP3_STATUS_T CFG_Parse_Autorun(CFG_AUTO_RUN_T *run, const char *p) {
	char token_path[CFG_MAX_AUTO_RUN_PATH_LENGTH] = { ASCII_NULL };
	if (IS_ZERO(CFG_Read_Token(token_path, &p, CFG_MAX_AUTO_RUN_PATH_LENGTH))) {
		D("[EP3 CFG E]: %s\n", "The 'autorun' line without a path, skipped.");
		return RESULT_CFG_FAIL_AUTORUN_WITH_NO_PATH;
	}
	PORTABLE_u_atou(token_path, run->path);
	D("[EP3 CFG I]: autorun path: %s\n", token_path);

	run->event = 0x00000000UL;
	CFG_Skip_Line_Spaces(&p);
	char token_event[CFG_TOKEN_INT_MAX_LENGTH] = { ASCII_NULL };
	const char *addr_s = "0x";

	if (IS_ZERO(PORTABLE_strncmp(p, addr_s, CFG_TOKEN_ADDR_SUFFIX_LENGTH))) {
		CFG_Read_Token(token_event, &p, CFG_TOKEN_INT_MAX_LENGTH);
		run->event = PORTABLE_HEX_To_UINT32(token_event + CFG_TOKEN_ADDR_SUFFIX_LENGTH);
		if (run->event == 0x00000000UL) {
			D("[EP3 CFG E]: %s\n", "Wrong '0x00000000' event!");
			return RESULT_CFG_FAIL_AUTORUN_EVENT_IS_NULL;
		}
	}
	D("[EP3 CFG I]: autorun event: 0x%08X\n", run->event);

	run->args[0] = UNICODE_NULL;
	char token_args[CFG_MAX_AUTO_RUN_ARGS_LENGTH] = { ASCII_NULL };
	if (IS_ZERO(CFG_Read_Token_With_Spaces(token_args, &p, CFG_MAX_AUTO_RUN_ARGS_LENGTH))) {
		D("[EP3 CFG I]: %s\n", "Args token is empty.");
		return RESULT_CFG_OK;
	}
	PORTABLE_u_atou(token_args, run->args);
	D("[EP3 CFG I]: autorun args: %s\n", token_args);

	return RESULT_CFG_OK;
}

EP3_INTERNAL EP3_STATUS_T CFG_General_Parse(CFG_GEN_T *cfg, const char *buf) {
	if (IS_NULL(cfg)) {
		return RESULT_CFG_FAIL_NULL_ARG;
	}
	if (IS_EMPTY_STR(buf)) {
		return RESULT_CFG_FAIL_EMPTY_STRING;
	}

	memset(cfg, 0, sizeof(CFG_GEN_T));

	const char *p = buf;
	UINT32 autorun_cnt = 0;

	while (*p) {
		if (CFG_Directive(p)) {
			const char *max_def = "max_def ";
			const char *max_exe = "max_exe ";
			const char *max_env = "max_env ";
			const char *libpath = "libpath ";
			const char *autorun = "autorun ";

			const char *line = p;

			if (IS_ZERO(PORTABLE_strncmp(p, max_def, CFG_VALUE_OFFSET))) {
				const char *t = line + CFG_VALUE_OFFSET;
				cfg->max_def = CFG_Read_Integer(&t);
				D("[EP3 CFG I]: max_def=%d\n", cfg->max_def);
			} else if (IS_ZERO(PORTABLE_strncmp(p, max_exe, CFG_VALUE_OFFSET))) {
				const char *t = line + CFG_VALUE_OFFSET;
				cfg->max_exe = CFG_Read_Integer(&t);
				D("[EP3 CFG I]: max_exe=%d\n", cfg->max_exe);
			} else if (IS_ZERO(PORTABLE_strncmp(p, max_env, CFG_VALUE_OFFSET))) {
				const char *t = line + CFG_VALUE_OFFSET;
				cfg->max_env = CFG_Read_Integer(&t);
				D("[EP3 CFG I]: max_env=%d\n", cfg->max_env);
			} else if (IS_ZERO(PORTABLE_strncmp(p, libpath, CFG_VALUE_OFFSET))) {
				const char *t = line + CFG_VALUE_OFFSET;
				if (CFG_Parse_Libpath(cfg, t) != RESULT_CFG_OK) {
					D("[EP3 CFG E]: %s\n", "Cannot parse 'libpath' configuration.");
					return RESULT_CFG_FAIL_LIBPATH_CANNOT_PARSE;
				}
			} else if (IS_ZERO(PORTABLE_strncmp(p, autorun, CFG_VALUE_OFFSET))) {
				const char *t = line + CFG_VALUE_OFFSET;
				if (CFG_Parse_Autorun(&cfg->autorun[autorun_cnt], t) != RESULT_CFG_OK) {
					D("[EP3 CFG E]: %s\n", "Cannot parse 'autorun' configuration.");
					return RESULT_CFG_FAIL_AUTORUN_CANNOT_PARSE;
				}
				autorun_cnt++;
			}
		}
		PORTABLE_Line_Next(&p);
	}

	cfg->autorun_cnt = autorun_cnt;

	D("[EP3 CFG I]: autorun count: %d\n", cfg->autorun_cnt);

	return RESULT_CFG_OK;
}

EP3_INTERNAL EP3_STATUS_T CFG_Executable_Parse(CFG_EXE_T *cfg, const char *buf) {
	if (IS_NULL(cfg)) {
		return RESULT_CFG_FAIL_NULL_ARG;
	}
	if (IS_EMPTY_STR(buf)) {
		return RESULT_CFG_FAIL_EMPTY_STRING;
	}

	memset(cfg, 0, sizeof(CFG_EXE_T));

	const char *p = buf;

	while (*p) {
		if (CFG_Directive(p)) {
			const char *addr_load = "addr_load ";
			const char *addr_save = "addr_save ";
			const char *addr_bit = "addr_bit ";

			const char *line = p;

			if (IS_ZERO(PORTABLE_strncmp(p, addr_load, CFG_ADDR_LOAD_OFFSET))) {
				const char *t = line + CFG_ADDR_LOAD_OFFSET;
				cfg->addr_load = CFG_Read_Integer(&t);
				D("[EP3 CFG I]: addr_load=0x%08X\n", cfg->addr_load);
			} else if (IS_ZERO(PORTABLE_strncmp(p, addr_save, CFG_ADDR_SAVE_OFFSET))) {
				const char *t = line + CFG_ADDR_SAVE_OFFSET;
				cfg->addr_save = (BOOL) CFG_Read_Integer(&t);
				D("[EP3 CFG I]: addr_save=%d\n", cfg->addr_save);
			} else if (IS_ZERO(PORTABLE_strncmp(p, addr_bit, CFG_ADDR_BIT_OFFSET))) {
				const char *t = line + CFG_ADDR_BIT_OFFSET;
				cfg->addr_bit = (BOOL) CFG_Read_Integer(&t);
				D("[EP3 CFG I]: addr_bit=%d\n", cfg->addr_bit);
			}
		}
		PORTABLE_Line_Next(&p);
	}

	if (IS_NULL_ADDR(cfg->addr_load)) {
		D("[EP3 CFG E]: %s\n", "Wrong '0x00000000' load address!");
		return RESULT_CFG_FAIL_LOAD_ADDR_IS_NULL;
	}

	return RESULT_CFG_OK;
}

// TODO: Move huge things of this to Component?
EP3_EXTERNAL EP3_STATUS_T CFG_General_Load(CFG_GEN_T *cfg, const char *file_name) {
	if (IS_NULL(cfg)) {
		return RESULT_CFG_FAIL_NULL_ARG;
	}
	if (IS_EMPTY_STR(file_name)) {
		return RESULT_CFG_FAIL_EMPTY_STRING;
	}

	memset(cfg, 0, sizeof(CFG_GEN_T));

	WCHAR file_path[FS_COMPONENT_PATH_MAX];
	if (FS_Find_Component(file_name, file_path) != STATUS_FS_OK) {
		D("[EP3 CFG E]: Cannot find '%s' config.\n", file_name);
		return RESULT_CFG_FAIL_FILE_NOT_FOUND;
	}

	const DL_FS_SIZE_T file_size = DL_FsSGetFileSize(file_path, DL_FS_OWNER_RESERVED);
	if (file_size < FS_FILE_SIZE_TOO_SMALL) {
		D("[EP3 CFG E]: Config '%s' too small (%d bytes).\n", file_name, file_size);
		return RESULT_CFG_FAIL_FILE_TOO_SMALL;
	}

	const DL_FS_HANDLE_T file_handle = DL_FsOpenFile(file_path, DL_FS_READ_MODE, DL_FS_OWNER_RESERVED);
	if (file_handle == DL_FS_HANDLE_INVALID) {
		D("[EP3 CFG E]: Cannot open '%s' config.\n", file_name);
		return RESULT_CFG_FAIL_FILE_CANT_OPEN;
	}

	/* Add additional 4 bytes to add line ending characters. */
	char *buf = (char *) MEM_Alloc(file_size + 4);
	if (IS_NULL(buf)) {
		D("[EP3 CFG E]: Cannot allocate %d bytes for buffer.\n", file_size + 4);
		DL_FsCloseFile(file_handle);
		return RESULT_CFG_FAIL_FILE_CANT_ALLOCATE_BUFFER;
	}
	memset(buf, 0, file_size + 4);

	DL_FS_COUNT_T elements_read;
	const DL_FS_RESULT_T fs_res = DL_FsReadFile(buf, file_size, 1, file_handle, &elements_read);
	if ((fs_res != DL_FS_RESULT_SUCCESS) || (elements_read != 1)) {
		D("[EP3 CFG E]: Failed to read '%s' into '0x%08X' buffer.\n", file_name, (UINTPTR) buf);
		MEM_Free(buf);
		DL_FsCloseFile(file_handle);
		return RESULT_CFG_FAIL_FILE_CANT_READ_TO_BUFFER;
	}

	L("[EP3 CFG I]: Loaded %d bytes to '0x%08X' buffer.\n", file_size, (UINTPTR) buf);

	DL_FsCloseFile(file_handle);

	/* Add a proper line endings (if missed). */
	if (buf[file_size - 1] != '\r' && buf[file_size - 1] != '\n') {
		D("[EP3 CFG W]: %s\n", "No crlf at end of file.");
		buf[file_size + 0] = '\r';
		buf[file_size + 1] = '\n';
	}

	if (CFG_General_Parse(cfg, buf) != RESULT_CFG_OK) {
		D("[EP3 CFG E]: Failed to parse '%s'.\n", file_name);
		MEM_Free(buf);
		return RESULT_CFG_FAIL_FILE_CANT_PARSE;
	}

	MEM_Free(buf);

	D("[EP3 CFG I]: %s\n", "Config parsed:");
	D("[EP3 CFG I]:  max_def=%d\n", cfg->max_def);
	D("[EP3 CFG I]:  max_exe=%d\n", cfg->max_exe);
	D("[EP3 CFG I]:  max_env=%d\n", cfg->max_env);
	D("[EP3 CFG I]:  autorun_cnt=%d\n", cfg->autorun_cnt);
	D("[EP3 CFG I]:  libpath_cnt=%d\n", cfg->libpath_cnt);

	return RESULT_CFG_OK;
}

EP3_EXTERNAL EP3_STATUS_T CFG_Executable_Load(CFG_EXE_T *cfg, const WCHAR *file_path) {
	if (IS_NULL(cfg)) {
		P();
		return RESULT_CFG_FAIL_NULL_ARG;
	}
	if (IS_EMPTY_STR(file_path)) {
		P();
		return RESULT_CFG_FAIL_EMPTY_STRING;
	}

	memset(cfg, 0, sizeof(CFG_EXE_T));

	INT32 path_len = PORTABLE_u_strlen(file_path);
	if (path_len >= (DL_FS_MAX_FILE_NAME_LENGTH - 5)) {
		P();
		return RESULT_CFG_FAIL_FILE_TOO_LONG_NAME;
	}

	WCHAR cfg_path[DL_FS_MAX_PATH_NAME_LENGTH] = { UNICODE_NULL };
	PORTABLE_u_strncat(cfg_path, file_path, path_len);
	cfg_path[path_len++] = '.';
	cfg_path[path_len++] = 'c';
	cfg_path[path_len++] = 'f';
	cfg_path[path_len++] = 'g';
	cfg_path[path_len] = UNICODE_NULL;

	const DL_FS_SIZE_T file_size = DL_FsSGetFileSize(cfg_path, DL_FS_OWNER_RESERVED);
	if (file_size < FS_FILE_SIZE_TOO_SMALL) {
		DU("[EP3 CFG E]: No executable config found: %s\n", cfg_path);
		return RESULT_CFG_FAIL_FILE_TOO_SMALL;
	}

	const DL_FS_HANDLE_T file_handle = DL_FsOpenFile(cfg_path, DL_FS_READ_MODE, DL_FS_OWNER_RESERVED);
	if (file_handle == DL_FS_HANDLE_INVALID) {
		DU("[EP3 CFG E]: Cannot open '%s' config.\n", cfg_path);
		return RESULT_CFG_FAIL_FILE_CANT_OPEN;
	}

	/* Add additional 4 bytes to add line ending characters. */
	char *buf = (char *) MEM_Alloc(file_size + 4);
	if (IS_NULL(buf)) {
		D("[EP3 CFG E]: Cannot allocate %d bytes for buffer.\n", file_size + 4);
		DL_FsCloseFile(file_handle);
		return RESULT_CFG_FAIL_FILE_CANT_ALLOCATE_BUFFER;
	}
	memset(buf, 0, file_size + 4);

	DL_FS_COUNT_T elements_read;
	const DL_FS_RESULT_T fs_res = DL_FsReadFile(buf, file_size, 1, file_handle, &elements_read);
	if ((fs_res != DL_FS_RESULT_SUCCESS) || (elements_read != 1)) {
		D("[EP3 CFG E]: Failed to read config into '0x%08X' buffer.\n", (UINTPTR) buf);
		MEM_Free(buf);
		DL_FsCloseFile(file_handle);
		return RESULT_CFG_FAIL_FILE_CANT_READ_TO_BUFFER;
	}

	L("[EP3 CFG I]: Loaded %d bytes to '0x%08X' buffer.\n", file_size, (UINTPTR) buf);

	DL_FsCloseFile(file_handle);

	/* Add a proper line endings (if missed). */
	if (buf[file_size - 1] != '\r' && buf[file_size - 1] != '\n') {
		D("[EP3 CFG W]: %s\n", "No crlf at end of file.");
		buf[file_size + 0] = '\r';
		buf[file_size + 1] = '\n';
	}

	if (CFG_Executable_Parse(cfg, buf) != RESULT_CFG_OK) {
		DU("[EP3 CFG E]: Failed to parse '%s'.\n", cfg_path);
		MEM_Free(buf);
		return RESULT_CFG_FAIL_FILE_CANT_PARSE;
	}

	MEM_Free(buf);

	D("[EP3 CFG I]: %s\n", "Config parsed:");
	D("[EP3 CFG I]:  addr_load=0x%08X\n", (UINTPTR) cfg->addr_load);
	D("[EP3 CFG I]:  addr_save=%d\n", cfg->addr_save);
	D("[EP3 CFG I]:  addr_bit=%d\n", cfg->addr_bit);

	return RESULT_CFG_OK;
}
