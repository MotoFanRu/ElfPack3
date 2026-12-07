#ifndef P2K_EP3_CFG_CONFIG_H
#define P2K_EP3_CFG_CONFIG_H

#include "P2K_SDK_Base.h"

#include "P2K_EP3_Base.h"

#ifdef __cplusplus
extern "C" {
#endif /* __cplusplus */

#define CFG_TOKEN_STR_MAX_LENGTH                           (64)
#define CFG_TOKEN_INT_MAX_LENGTH                           (16)
#define CFG_TOKEN_ADDR_SUFFIX_LENGTH                       (2)

#define CFG_VALUE_OFFSET                                   (8)
#define CFG_ADDR_LOAD_OFFSET                               (10)
#define CFG_ADDR_SAVE_OFFSET                               (10)
#define CFG_ADDR_BIT_OFFSET                                (9)

#define CFG_MAX_LIB_PATH_ENTRIES                           (3)
#define CFG_MAX_LIB_PATH_LENGTH                            (16)
#define CFG_MAX_AUTO_RUN_ENTRIES                           (16)
#define CFG_MAX_AUTO_RUN_PATH_LENGTH                       (64)
#define CFG_MAX_AUTO_RUN_ARGS_LENGTH                       (64)

#define CFG_MAX_FILE_SIZE                                  (2048)
#define CFG_TEXT_OPTIONS_MAX_COUNT                         (32)

typedef struct tagCFG_LIB_PATH_T {
	WCHAR path[CFG_MAX_LIB_PATH_LENGTH];
} CFG_LIB_PATH_T;

typedef struct tagCFG_AUTO_RUN_T {
	UINT32 event;
	WCHAR path[CFG_MAX_AUTO_RUN_PATH_LENGTH];
	WCHAR args[CFG_MAX_AUTO_RUN_ARGS_LENGTH];
} CFG_AUTO_RUN_T;

typedef struct tagCFG_GEN_T {
	UINT16 max_def;
	UINT8 max_exe;
	UINT8 max_env;
	CFG_LIB_PATH_T libpath[CFG_MAX_LIB_PATH_ENTRIES];
	CFG_AUTO_RUN_T autorun[CFG_MAX_AUTO_RUN_ENTRIES];
	UINT8 autorun_cnt;
	UINT8 libpath_cnt;
} CFG_GEN_T;

typedef struct tagCFG_EXE_T {
	ADDR addr_load;
	BOOL addr_save;
	BOOL addr_bit;
} CFG_EXE_T;

enum tagCFG_VAL_T {
	CFG_VAL_DEC                                            = 0x00,
	CFG_VAL_HEX                                            = 0x01,
	CFG_VAL_STR                                            = 0x02,
};
typedef UINT8                                              CFG_VAL_T;

typedef struct tagCFG_OPT_T {
	const char *name;
	void *value;
	SIZE_T size;
	CFG_VAL_T type;
} CFG_OPT_T;

EP3_PUBLIC_API EP3_STATUS_T EP3_API_CFG_BIN_Load(void *cfg, SIZE_T size, const WCHAR *exe_file_path);
EP3_PUBLIC_API EP3_STATUS_T EP3_API_CFG_BIN_Save(const void *cfg, SIZE_T size, const WCHAR *exe_file_path);

EP3_PUBLIC_API EP3_STATUS_T EP3_API_CFG_TXT_Load(
	CFG_OPT_T *opts,
	SIZE_T count,
	const WCHAR *exe_file_path
);

EP3_PUBLIC_API EP3_STATUS_T EP3_API_CFG_TXT_Save(
	const CFG_OPT_T *opts,
	SIZE_T count,
	const WCHAR *exe_file_path
);

EP3_EXTERNAL EP3_STATUS_T CFG_General_Load(CFG_GEN_T *cfg, const char *file_name);
EP3_EXTERNAL EP3_STATUS_T CFG_Executable_Load(CFG_EXE_T *cfg, const WCHAR *exe_file_path);

#if defined(FTR_HOST_BUILD)

EP3_INTERNAL BOOL CFG_Directive(const char *line);
EP3_INTERNAL void CFG_Skip_Line_Spaces(const char **p);

EP3_INTERNAL UINT32 CFG_Read_Token(char *token, const char **p, UINT32 max_len);
EP3_INTERNAL UINT32 CFG_Read_Token_With_Spaces(char *token, const char **p, UINT32 max_len);
EP3_INTERNAL UINT32 CFG_Read_Integer(const char **p);

EP3_INTERNAL EP3_STATUS_T CFG_Parse_Libpath(CFG_GEN_T *cfg, const char *p);
EP3_INTERNAL EP3_STATUS_T CFG_Parse_Autorun(CFG_AUTO_RUN_T *run, const char *p);

EP3_INTERNAL EP3_STATUS_T CFG_General_Parse(CFG_GEN_T *cfg, const char *buf);
EP3_INTERNAL EP3_STATUS_T CFG_Executable_Parse(CFG_EXE_T *cfg, const char *buf);

EP3_INTERNAL EP3_STATUS_T CFG_Make_Config_Path(WCHAR *cfg_path, const WCHAR *exe_file_path, const WCHAR *ext);

EP3_INTERNAL void CFG_Parse_Option_Line(CFG_OPT_T *opts, SIZE_T count, const char *line);
EP3_INTERNAL EP3_STATUS_T CFG_Format_Option_Line(char *buf, SIZE_T cap, SIZE_T *pos, const CFG_OPT_T *opt);

#endif /* FTR_HOST_BUILD */

#ifdef __cplusplus
}
#endif /* __cplusplus */

#endif /* P2K_EP3_CFG_CONFIG_H */
