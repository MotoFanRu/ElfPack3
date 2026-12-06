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

EP3_EXTERNAL EP3_STATUS_T CFG_General_Load(CFG_GEN_T *cfg, const char *file_name);
EP3_EXTERNAL EP3_STATUS_T CFG_Executable_Load(CFG_EXE_T *cfg, const WCHAR *exe_file_path);

#if defined(FTR_HOST_BUILD)

EP3_INTERNAL BOOL CFG_Directive(const char *line);
EP3_INTERNAL void CFG_Skip_Line_Spaces(const char **p);

EP3_INTERNAL UINT32 CFG_Read_Token(char *token, const char **p, const UINT32 max_len);
EP3_INTERNAL UINT32 CFG_Read_Token_With_Spaces(char *token, const char **p, const UINT32 max_len);
EP3_INTERNAL UINT32 CFG_Read_Integer(const char **p);

EP3_INTERNAL EP3_STATUS_T CFG_Parse_Libpath(CFG_GEN_T *cfg, const char *p);
EP3_INTERNAL EP3_STATUS_T CFG_Parse_Autorun(CFG_AUTO_RUN_T *run, const char *p);

EP3_INTERNAL EP3_STATUS_T CFG_General_Parse(CFG_GEN_T *cfg, const char *buf);
EP3_INTERNAL EP3_STATUS_T CFG_Executable_Parse(CFG_EXE_T *cfg, const char *buf);

#endif /* FTR_HOST_BUILD */

#ifdef __cplusplus
}
#endif /* __cplusplus */

#endif /* P2K_EP3_CFG_CONFIG_H */
