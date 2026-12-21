#include <P2K_SDK_Base.h>
#include <P2K_C_Lib_Portable.h>
#include <P2K_UIS_Ustring_Portable.h>

#include <P2K_Logger.h>

#include <P2K_EP3_Base.h>
#include <P2K_EP3_Args.h>
#include <P2K_EP3_Memory.h>
#include <P2K_EP3_File_System.h>
#include <P2K_EP3_Parser_Portable.h>
#include <P2K_EP3_CFG_Config.h>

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

	char token_path[BSG_MAX_DIR_PATH_LENGTH] = { ASCII_NULL };

	if (IS_ZERO(CFG_Read_Token(token_path, &p, BSG_MAX_DIR_PATH_LENGTH))) {
		P();
		return STATUS_CFG_FAIL_PARSE_TOKEN_EMPTY;
	}
	cfg->libpath_cnt = 1;
	PORTABLE_u_atou(token_path, cfg->libpath[0].path);
	D("[EP3 CFG D]:  libpath %d: %s\n", cfg->libpath_cnt, token_path);

	if (IS_ZERO(CFG_Read_Token(token_path, &p, BSG_MAX_DIR_PATH_LENGTH))) {
		P();
		return STATUS_CFG_OK_PARSE;
	}
	cfg->libpath_cnt = 2;
	PORTABLE_u_atou(token_path, cfg->libpath[1].path);
	D("[EP3 CFG D]:  libpath %d: %s\n", cfg->libpath_cnt, token_path);

	if (IS_ZERO(CFG_Read_Token(token_path, &p, BSG_MAX_DIR_PATH_LENGTH))) {
		P();
		return STATUS_CFG_OK_PARSE;
	}
	cfg->libpath_cnt = 3;
	PORTABLE_u_atou(token_path, cfg->libpath[2].path);
	D("[EP3 CFG D]:  libpath %d: %s\n", cfg->libpath_cnt, token_path);

	return STATUS_CFG_OK_PARSE;
}

EP3_INTERNAL EP3_STATUS_T CFG_Parse_Autorun(CFG_AUTO_RUN_T *run, const char *p) {
	char token_path[BSG_MAX_FILE_PATH_LENGTH] = { ASCII_NULL };
	if (IS_ZERO(CFG_Read_Token(token_path, &p, BSG_MAX_FILE_PATH_LENGTH))) {
		P();
		return STATUS_CFG_FAIL_PARSE_TOKEN_EMPTY;
	}
	PORTABLE_u_atou(token_path, run->path);
	D("[EP3 CFG D]:  autorun path: %s\n", token_path);

	run->event = 0x00000000UL;
	CFG_Skip_Line_Spaces(&p);
	char token_event[CFG_TOKEN_INT_MAX_LENGTH] = { ASCII_NULL };
	const char *addr_s = "0x";

	if (IS_ZERO(PORTABLE_strncmp(p, addr_s, CFG_TOKEN_ADDR_SUFFIX_LENGTH))) {
		P();
		CFG_Read_Token(token_event, &p, CFG_TOKEN_INT_MAX_LENGTH);
		run->event = PORTABLE_HEX_To_UINT32(token_event + CFG_TOKEN_ADDR_SUFFIX_LENGTH);
	}
	D("[EP3 CFG D]:  autorun event: 0x%08X\n", run->event);

	run->args[0] = UNICODE_NULL;
	char token_args[BSG_MAX_ARGS_LENGTH] = { ASCII_NULL };
	if (IS_ZERO(CFG_Read_Token_With_Spaces(token_args, &p, BSG_MAX_ARGS_LENGTH))) {
		D("[EP3 CFG D]:  autorun args: %s\n", "(empty)");
		return STATUS_CFG_OK_PARSE;
	}
	PORTABLE_u_atou(token_args, run->args);
	D("[EP3 CFG D]:  autorun args: %s\n", token_args);

	return STATUS_CFG_OK_PARSE;
}

EP3_INTERNAL EP3_STATUS_T CFG_General_Parse(CFG_GEN_T *cfg, const char *buf) {
	if (IS_NULL(cfg)) {
		P();
		return STATUS_CFG_FAIL_ARGS_NULL;
	}
	if (IS_EMPTY_STR(buf)) {
		P();
		return STATUS_CFG_FAIL_ARGS_EMPTY;
	}

	memset(cfg, 0, sizeof(CFG_GEN_T));

	const char *p = buf;
	UINT32 autorun_cnt = 0;

	cfg->libpath_max = 3;
	cfg->libpath = (CFG_LIB_PATH_T *) MEM_Alloc(sizeof(CFG_LIB_PATH_T) * cfg->libpath_max);
	if (IS_NULL(cfg->libpath)) {
		P();
		return STATUS_CFG_FAIL_CANT_ALLOCATE;
	}
	memset(cfg->libpath, 0, sizeof(CFG_LIB_PATH_T) * cfg->libpath_max);

	BOOL is_max_exe_parsed = FALSE;
	EP3_STATUS_T ret_status = STATUS_CFG_OK_PARSE;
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
				D("[EP3 CFG D]:  max_def=%d\n", cfg->max_def);
			} else if (IS_ZERO(PORTABLE_strncmp(p, max_exe, CFG_VALUE_OFFSET)) && !is_max_exe_parsed) {
				const char *t = line + CFG_VALUE_OFFSET;
				cfg->max_exe = CFG_Read_Integer(&t);
				D("[EP3 CFG D]:  max_exe=%d\n", cfg->max_exe);
				cfg->autorun_max = cfg->max_exe;
				D("[EP3 CFG D]:  autorun_max=%d\n", cfg->autorun_max);
				if (IS_ZERO(cfg->autorun_max)) {
					P();
					ret_status = STATUS_CFG_FAIL_PARSE_AUTORUN_IS_FULL;
					break;
				}
				cfg->autorun = (CFG_AUTO_RUN_T *) MEM_Alloc(sizeof(CFG_AUTO_RUN_T) * cfg->autorun_max);
				if (IS_NULL(cfg->autorun)) {
					P();
					ret_status = STATUS_CFG_FAIL_CANT_ALLOCATE;
					break;
				}
				memset(cfg->autorun, 0, sizeof(CFG_AUTO_RUN_T) * cfg->autorun_max);
				is_max_exe_parsed = TRUE;
			} else if (IS_ZERO(PORTABLE_strncmp(p, max_env, CFG_VALUE_OFFSET))) {
				const char *t = line + CFG_VALUE_OFFSET;
				cfg->max_env = CFG_Read_Integer(&t);
				D("[EP3 CFG D]:  max_env=%d\n", cfg->max_env);
			} else if (IS_ZERO(PORTABLE_strncmp(p, libpath, CFG_VALUE_OFFSET))) {
				const char *t = line + CFG_VALUE_OFFSET;
				if (CFG_Parse_Libpath(cfg, t) != STATUS_CFG_OK_PARSE) {
					P();
					ret_status = STATUS_CFG_FAIL_PARSE_LIBPATH;
					break;
				}
			} else if (IS_ZERO(PORTABLE_strncmp(p, autorun, CFG_VALUE_OFFSET))) {
				if (autorun_cnt >= cfg->autorun_max) {
					P();
					ret_status = STATUS_CFG_FAIL_PARSE_AUTORUN_IS_FULL;
					break;
				}
				const char *t = line + CFG_VALUE_OFFSET;
				if (CFG_Parse_Autorun(&cfg->autorun[autorun_cnt], t) != STATUS_CFG_OK_PARSE) {
					P();
					ret_status = STATUS_CFG_FAIL_PARSE_AUTORUN;
					break;
				}
				autorun_cnt++;
			}
		}
		PORTABLE_Line_Next(&p);
	}

	if (ret_status != STATUS_CFG_OK_PARSE) {
		P();
		if (IS_NOT_NULL(cfg->libpath)) {
			P();
			MEM_Free(cfg->libpath);
			cfg->libpath = NULL;
		}
		if (IS_NOT_NULL(cfg->autorun)) {
			P();
			MEM_Free(cfg->autorun);
			cfg->autorun = NULL;
		}
	} else {
		cfg->autorun_cnt = autorun_cnt;
		D("[EP3 CFG D]:  autorun cnt: %d\n", cfg->autorun_cnt);
	}
	return ret_status;
}

EP3_INTERNAL EP3_STATUS_T CFG_Executable_Parse(CFG_EXE_T *cfg, const char *buf) {
	if (IS_NULL(cfg)) {
		P();
		return STATUS_CFG_FAIL_ARGS_NULL;
	}
	if (IS_EMPTY_STR(buf)) {
		P();
		return STATUS_CFG_FAIL_ARGS_EMPTY;
	}

	memset(cfg, 0, sizeof(CFG_EXE_T));

	const char *p = buf;

	while (*p) {
		if (CFG_Directive(p)) {
			const char *addr_load = "addr_load ";
			const char *addr_save = "addr_save ";
			const char *addr_bit  = "addr_bit " ;
			const char *ev_base   = "ev_base "  ;

			const char *line = p;

			if (IS_ZERO(PORTABLE_strncmp(p, addr_load, CFG_ADDR_LOAD_OFFSET))) {
				const char *t = line + CFG_ADDR_LOAD_OFFSET;
				cfg->addr_load = CFG_Read_Integer(&t);
				D("[EP3 CFG D]:  addr_load=0x%08X\n", cfg->addr_load);
			} else if (IS_ZERO(PORTABLE_strncmp(p, addr_save, CFG_ADDR_SAVE_OFFSET))) {
				const char *t = line + CFG_ADDR_SAVE_OFFSET;
				cfg->addr_save = (BOOL) CFG_Read_Integer(&t);
				D("[EP3 CFG D]:  addr_save=%d\n", cfg->addr_save);
			} else if (IS_ZERO(PORTABLE_strncmp(p, addr_bit, CFG_ADDR_BIT_OFFSET))) {
				const char *t = line + CFG_ADDR_BIT_OFFSET;
				cfg->addr_bit = (BOOL) CFG_Read_Integer(&t);
				D("[EP3 CFG D]:  addr_bit=%d\n", cfg->addr_bit);
			} else if (IS_ZERO(PORTABLE_strncmp(p, ev_base, CFG_EV_BASE_OFFSET))) {
				const char *t = line + CFG_EV_BASE_OFFSET;
				cfg->ev_base = CFG_Read_Integer(&t);
				D("[EP3 CFG D]:  ev_base=0x%08X\n", cfg->ev_base);
			}
		}
		PORTABLE_Line_Next(&p);
	}

	if (IS_NULL_ADDR(cfg->addr_load)) {
		P();
		return STATUS_CFG_FAIL_PARSE_LOAD_ADDR_NULL;
	}

	return STATUS_CFG_OK_PARSE;
}

EP3_INTERNAL EP3_STATUS_T CFG_General_Load(CFG_GEN_T *cfg, const char *file_name) {
	P();

	if (IS_NULL(cfg)) {
		P();
		return STATUS_CFG_FAIL_ARGS_NULL;
	}

	memset(cfg, 0, sizeof(CFG_GEN_T));

	LOAD_ARGS_T args = { 0 };
	EP3_STATUS_T ret_status = FS_Find_Component(&args, file_name);
	if (ret_status != STATUS_FST_OK) {
		D("[EP3 CFG E]: Not found: %s\n", file_name);
		D("[EP3 CFG E]: (FS_Find_Component) ret=0x%08X\n", (UINT32) ret_status);
		return ret_status;
	}

	args.min_size = FS_FILE_SIZE_TOO_SMALL;
	args.max_size = 0x1000; /* 4 KiB */
	args.min_size = FS_FILE_SIZE_TOO_SMALL;
	args.load_mode = LOAD_MODE_ALLOC;
	ret_status = FS_Load_Text_File(&args);
	if (ret_status != STATUS_FST_OK) {
		D("[EP3 CFG E]: Load error: %s\n", file_name);
		D("[EP3 CFG E]: (FS_Load_Text_File) ret=0x%08X\n", (UINT32) ret_status);
		return ret_status;
	}

	ret_status = CFG_General_Parse(cfg, (const char *) args.load_addr);
	if (ret_status != STATUS_CFG_OK_PARSE) {
		D("[EP3 CFG E]: Parse error: %s\n", file_name);
		D("[EP3 CFG E]: (CFG_General_Parse) ret=0x%08X\n", (UINT32) ret_status);
		MEM_Free((void *) args.load_addr);
		return ret_status;
	}

	MEM_Free((void *) args.load_addr);

	DU("[EP3 CFG D]: %s\n", args.fpath);
	D("[EP3 CFG D]:  max_def=%d\n", cfg->max_def);
	D("[EP3 CFG D]:  max_exe=%d\n", cfg->max_exe);
	D("[EP3 CFG D]:  max_env=%d\n", cfg->max_env);
	D("[EP3 CFG D]:  autorun_cnt=%d\n", cfg->autorun_cnt);
	D("[EP3 CFG D]:  libpath_cnt=%d\n", cfg->libpath_cnt);

	return STATUS_CFG_OK;
}

EP3_EXTERNAL EP3_STATUS_T CFG_General_Init(CFG_GEN_T **cfg, const char *file_name) {
	P();

	if (IS_NULL(cfg)) {
		P();
		return STATUS_CFG_FAIL_ARGS_NULL;
	}

	*cfg = NULL;

	CFG_GEN_T *cfg_gen = (CFG_GEN_T *) MEM_Alloc(sizeof(CFG_GEN_T));
	if (IS_NULL(cfg_gen)) {
		P();
		return STATUS_CFG_FAIL_CANT_ALLOCATE;
	}

	memset(cfg_gen, 0, sizeof(CFG_GEN_T));

	const EP3_STATUS_T ret_status = CFG_General_Load(cfg_gen, file_name);
	if (ret_status != STATUS_CFG_OK) {
		P();
		MEM_Free((void *) cfg_gen);
		return ret_status;
	}

	*cfg = cfg_gen;

	return STATUS_CFG_OK;
}

EP3_EXTERNAL EP3_STATUS_T CFG_Executable_Load(CFG_EXE_T *cfg, const WCHAR *exe_file_path) {
	P();

	if (IS_NULL(cfg)) {
		P();
		return STATUS_CFG_FAIL_ARGS_NULL;
	}
	if (IS_EMPTY_STR(exe_file_path)) {
		P();
		return STATUS_CFG_FAIL_ARGS_EMPTY;
	}
	memset(cfg, 0, sizeof(CFG_EXE_T));

	INT32 len_path = PORTABLE_u_strlen(exe_file_path);
	if ((len_path + 4) >= BSG_MAX_FILE_PATH_LENGTH) {
		P();
		return STATUS_CFG_FAIL_ARGS_WRONG;
	}

	WCHAR cfg_path[BSG_MAX_FILE_PATH_LENGTH] = { UNICODE_NULL };
	PORTABLE_u_strncat(cfg_path, exe_file_path, len_path);
	cfg_path[len_path++] = L'.';
	cfg_path[len_path++] = L'c';
	cfg_path[len_path++] = L'f';
	cfg_path[len_path++] = L'g';
	cfg_path[len_path  ] = UNICODE_NULL;

	LOAD_ARGS_T args = { 0 };
	args.fpath[0] = UNICODE_NULL;
	PORTABLE_u_strncat(args.fpath, cfg_path, len_path + 4);
	args.min_size = FS_FILE_SIZE_TOO_SMALL;
	args.max_size = 0x400; /* 1 KiB */
	args.load_mode = LOAD_MODE_ALLOC;
	EP3_STATUS_T ret_status = FS_Load_Text_File(&args);
	if (ret_status != STATUS_FST_OK) {
		DU("[EP3 CFG E]: Not found: %s\n", cfg_path);
		D("[EP3 CFG E]: (FS_Load_Text_File) ret=0x%08X\n", (UINT32) ret_status);
		return ret_status;
	}

	ret_status = CFG_Executable_Parse(cfg, (const char *) args.load_addr);
	if (ret_status != STATUS_CFG_OK_PARSE) {
		DU("[EP3 CFG E]: Parse error: %s\n", cfg_path);
		D("[EP3 CFG E]: (CFG_Executable_Parse) ret=0x%08X\n", (UINT32) ret_status);
		MEM_Free((void *) args.load_addr);
		return ret_status;
	}

	MEM_Free((void *) args.load_addr);

	DU("[EP3 CFG D]: %s\n", cfg_path);
	D("[EP3 CFG D]:  addr_load=" PRI_ADDR "\n", (ADDR) cfg->addr_load);
	D("[EP3 CFG D]:  addr_save=%d\n", cfg->addr_save);
	D("[EP3 CFG D]:  addr_bit=%d\n", cfg->addr_bit);

	return STATUS_CFG_OK;
}

EP3_INTERNAL EP3_STATUS_T CFG_Make_Config_Path(WCHAR *cfg_path, const WCHAR *exe_file_path, const WCHAR *ext) {
	if (IS_NULL(cfg_path)) {
		P();
		return STATUS_CFG_FAIL_ARGS_NULL;
	}
	cfg_path[0] = UNICODE_NULL;

	if (IS_EMPTY_STR(exe_file_path)) {
		P();
		return STATUS_CFG_FAIL_ARGS_EMPTY;
	}
	if (PORTABLE_u_strlen(ext) != 3) {
		P();
		return STATUS_CFG_FAIL_ARGS_WRONG;
	}
	if (!FS_Check_Path_Length(exe_file_path)) {
		P();
		return STATUS_CFG_FAIL_ARGS_WRONG;
	}
	const INT32 len_path = PORTABLE_u_strlen(exe_file_path);
	if ((len_path < 4) || (exe_file_path[len_path - 4] != L'.')) {
		P();
		return STATUS_CFG_FAIL_ARGS_WRONG;
	}

	PORTABLE_u_strncat(cfg_path, exe_file_path, len_path);
	cfg_path[len_path - 3] = ext[0];
	cfg_path[len_path - 2] = ext[1];
	cfg_path[len_path - 1] = ext[2];
	cfg_path[len_path - 0] = UNICODE_NULL;

	return STATUS_CFG_OK;
}

EP3_PUBLIC_API EP3_STATUS_T EP3_API_CFG_BIN_Load(void *cfg, const SIZE_T size, const WCHAR *exe_file_path) {
	P();

	if (IS_NULL(cfg)) {
		P();
		return STATUS_CFG_FAIL_ARGS_NULL;
	}
	if (IS_ZERO(size)) {
		P();
		return STATUS_CFG_FAIL_ARGS_WRONG;
	}
	if (size > CFG_MAX_FILE_SIZE) {
		P();
		return STATUS_CFG_FAIL_ARGS_WRONG;
	}

	WCHAR cfg_path[BSG_MAX_FILE_PATH_LENGTH];
	EP3_STATUS_T ret_status = CFG_Make_Config_Path(cfg_path, exe_file_path, L"cfb");
	if (ret_status != STATUS_CFG_OK) {
		P();
		return ret_status;
	}

	LOAD_ARGS_T args = { 0 };
	args.fpath[0] = UNICODE_NULL;
	PORTABLE_u_strncat(args.fpath, cfg_path, PORTABLE_u_strlen(cfg_path));
	args.load_mode = LOAD_MODE_ALLOC;
	args.min_size = FS_FILE_SIZE_TOO_SMALL;
	args.max_size = CFG_MAX_FILE_SIZE;
	ret_status = FS_Load_Binary_File(&args);
	if (ret_status != STATUS_FST_OK) {
		DU("[EP3 CFG E]: Load cfg bin error: %s\n", cfg_path);
		D("[EP3 CFG E]: (FS_Load_Binary_File) ret=0x%08X\n", (UINT32) ret_status);
		return ret_status;
	}
	if (args.load_size != size) {
		D("[EP3 CFG E]: %s\n", "Missmatch size!");
		D("[EP3 CFG E]:  size=%d\n", size);
		D("[EP3 CFG E]:  load_size=%d\n", args.load_size);
		MEM_Free((void *) args.load_addr);
		return STATUS_CFG_FAIL_SIZE;
	}

	memcpy(cfg, (const void *) args.load_addr, (size_t) size);
	MEM_Free((void *) args.load_addr);
	LU("[EP3 CFG I]: Loaded: %s\n", cfg_path);
	L("[EP3 CFG I]:  size=%d\n", size);

	return STATUS_CFG_OK;
}

EP3_PUBLIC_API EP3_STATUS_T EP3_API_CFG_BIN_Save(const void *cfg, const SIZE_T size, const WCHAR *exe_file_path) {
	P();

	if (IS_NULL(cfg)) {
		P();
		return STATUS_CFG_FAIL_ARGS_NULL;
	}
	if (IS_ZERO(size)) {
		P();
		return STATUS_CFG_FAIL_ARGS_WRONG;
	}
	if (size > CFG_MAX_FILE_SIZE) {
		P();
		return STATUS_CFG_FAIL_SIZE;
	}

	WCHAR cfg_path[BSG_MAX_FILE_PATH_LENGTH];
	EP3_STATUS_T ret_status = CFG_Make_Config_Path(cfg_path, exe_file_path, L"cfb");
	if (ret_status != STATUS_CFG_OK) {
		P();
		return ret_status;
	}

	ret_status = FS_Save_File(cfg_path, cfg, size);
	if (ret_status != STATUS_FST_OK) {
		DU("[EP3 CFG E]: Save cfg bin error: %s\n", cfg_path);
		D("[EP3 CFG E]: (FS_Save_File) ret=0x%08X\n", (UINT32) ret_status);
		return ret_status;
	}

	LU("[EP3 CFG I]: Saved: %s\n", cfg_path);
	L("[EP3 CFG I]:  size=%d\n", size);

	return STATUS_CFG_OK;
}

EP3_INTERNAL void CFG_Parse_Option_Line(CFG_OPT_T *opts, const SIZE_T count, const char *line) {
	const char *p = line;
	char name_buf[CFG_TOKEN_STR_MAX_LENGTH] = { ASCII_NULL };

	if (IS_ZERO(CFG_Read_Token(name_buf, &p, CFG_TOKEN_STR_MAX_LENGTH))) {
		return;
	}

	const UINT32 name_len = (UINT32) PORTABLE_strlen(name_buf);

	for (SIZE_T i = 0; i < count; ++i) {
		const CFG_OPT_T *opt = &opts[i];
		if (IS_NULL(opt->name) || IS_NULL(opt->value)) {
			continue;
		}
		if (
			((UINT32) PORTABLE_strlen(opt->name) != name_len) ||
			IS_NOT_ZERO(PORTABLE_strncmp(name_buf, opt->name, name_len))
		) {
			continue;
		}

		if ((opt->type == CFG_VAL_DEC) || (opt->type == CFG_VAL_HEX)) {
			if (opt->size == sizeof(UINT32)) {
				*((UINT32 *) opt->value) = CFG_Read_Integer(&p);
			}
		} else if (opt->type == CFG_VAL_STR) {
			if (opt->size > 0) {
				CFG_Read_Token_With_Spaces((char *) opt->value, &p, (UINT32) opt->size);
			}
		}
		break;
	}
}

EP3_INTERNAL EP3_STATUS_T CFG_Format_Option_Line(char *buf, const SIZE_T cap, SIZE_T *pos, const CFG_OPT_T *opt) {
	if (IS_NULL(buf) || IS_NULL(pos) || IS_NULL(opt->name) || IS_NULL(opt->value)) {
		P();
		return STATUS_CFG_FAIL_ARGS_NULL;
	}
	if (IS_ZERO(opt->size)) {
		P();
		return STATUS_CFG_FAIL_ARGS_WRONG;
	}
	if (*pos >= cap) {
		P();
		return STATUS_CFG_FAIL_ARGS_WRONG;
	}

	const UINT32 rem = (UINT32) (cap - *pos);
	INT32 written;

	if (opt->type == CFG_VAL_DEC) {
		if (opt->size != sizeof(UINT32)) {
			return STATUS_CFG_FAIL_SIZE;
		}
		written = snprintf(buf + *pos, rem, "%s %u\n", opt->name, *((const UINT32 *) opt->value));
	} else if (opt->type == CFG_VAL_HEX) {
		if (opt->size != sizeof(UINT32)) {
			return STATUS_CFG_FAIL_SIZE;
		}
		written = snprintf(buf + *pos, rem, "%s 0x%08X\n", opt->name, *((const UINT32 *) opt->value));
	} else if (opt->type == CFG_VAL_STR) {
		char str_copy[CFG_TOKEN_STR_MAX_LENGTH] = { ASCII_NULL };
		UINT32 copy_len = (UINT32) opt->size;
		if (copy_len > CFG_TOKEN_STR_MAX_LENGTH) {
			copy_len = CFG_TOKEN_STR_MAX_LENGTH;
		}
		PORTABLE_strncpy(str_copy, (const char *) opt->value, copy_len);
		str_copy[copy_len - 1] = ASCII_NULL;

		written = snprintf(buf + *pos, rem, "%s %s\n", opt->name, str_copy);
	} else {
		return STATUS_CFG_FAIL_VALUE_UNKNOWN;
	}

	if ((written < 0) || ((UINT32) written >= rem)) {
		return STATUS_CFG_FAIL_SIZE;
	}

	*pos += (SIZE_T) written;

	return STATUS_CFG_OK;
}

EP3_PUBLIC_API EP3_STATUS_T EP3_API_CFG_TXT_Load(
	CFG_OPT_T *opts,
	const SIZE_T count,
	const WCHAR *exe_file_path
) {
	P();

	if (IS_NULL(opts)) {
		P();
		return STATUS_CFG_FAIL_ARGS_NULL;
	}
	if (IS_ZERO(count)) {
		P();
		return STATUS_CFG_FAIL_ARGS_WRONG;
	}
	if (count > CFG_TEXT_OPTIONS_MAX_COUNT) {
		P();
		return STATUS_CFG_FAIL_ARGS_WRONG;
	}

	LOAD_ARGS_T args = { 0 };
	EP3_STATUS_T ret_status = CFG_Make_Config_Path(args.fpath, exe_file_path, L"cft");
	if (ret_status != STATUS_CFG_OK) {
		P();
		return ret_status;
	}

	args.load_mode = LOAD_MODE_ALLOC;
	args.min_size = FS_FILE_SIZE_TOO_SMALL;
	args.max_size = CFG_MAX_FILE_SIZE - 2;
	ret_status = FS_Load_Text_File(&args);
	if (ret_status != STATUS_FST_OK) {
		DU("[EP3 CFG E]: Load cfg txt error: %s\n", args.fpath);
		D("[EP3 CFG E]: (FS_Load_Text_File) ret=0x%08X\n", (UINT32) ret_status);
		return ret_status;
	}

	const char *p = (const char *) args.load_addr;
	while (*p) {
		if (CFG_Directive(p)) {
			CFG_Parse_Option_Line(opts, count, p);
		}
		PORTABLE_Line_Next(&p);
	}

	MEM_Free((void *) args.load_addr);
	LU("[EP3 CFG I]: Loaded: %s\n", args.fpath);
	L("[EP3 CFG I]:  size=%d\n", args.load_size);

	return STATUS_CFG_OK;
}

EP3_PUBLIC_API EP3_STATUS_T EP3_API_CFG_TXT_Save(
	const CFG_OPT_T *opts,
	const SIZE_T count,
	const WCHAR *exe_file_path
) {
	P();

	if (IS_NULL(opts)) {
		P();
		return STATUS_CFG_FAIL_ARGS_NULL;
	}
	if (IS_ZERO(count)) {
		P();
		return STATUS_CFG_FAIL_ARGS_WRONG;
	}
	if (count > CFG_TEXT_OPTIONS_MAX_COUNT) {
		P();
		return STATUS_CFG_FAIL_ARGS_WRONG;
	}

	WCHAR cfg_path[BSG_MAX_FILE_PATH_LENGTH];
	EP3_STATUS_T ret_status = CFG_Make_Config_Path(cfg_path, exe_file_path, L"cft");
	if (ret_status != STATUS_CFG_OK) {
		P();
		return ret_status;
	}

	char *buf = (char *) MEM_Alloc(CFG_MAX_FILE_SIZE);
	if (IS_NULL(buf)) {
		D("[EP3 CFG E]: Cant allocate: %d\n", CFG_MAX_FILE_SIZE);
		return STATUS_CFG_FAIL_CANT_ALLOCATE;
	}
	buf[0] = ASCII_NULL;

	SIZE_T pos = 0;
	for (SIZE_T i = 0; i < count; ++i) {
		if (CFG_Format_Option_Line(buf, CFG_MAX_FILE_SIZE, &pos, &opts[i]) != STATUS_CFG_OK) {
			D("[EP3 CFG E]: %s\n", "Option wrong!");
			MEM_Free(buf);
			return STATUS_CFG_FAIL_OPTION_FORMAT;
		}
	}

	if (IS_ZERO(pos)) {
		MEM_Free(buf);
		return STATUS_CFG_FAIL_SIZE;
	}

	ret_status = FS_Save_File(cfg_path, buf, pos);
	MEM_Free(buf);
	if (ret_status != STATUS_FST_OK) {
		DU("[EP3 CFG E]: Save cfg txt error: %s\n", cfg_path);
		D("[EP3 CFG E]: (FS_Save_File) ret=0x%08X\n", (UINT32) ret_status);
		return ret_status;
	}

	LU("[EP3 CFG I]: Saved: %s\n", cfg_path);
	L("[EP3 CFG I]:  size=%d\n", pos);

	return STATUS_CFG_OK;
}
