#ifndef P2K_EP3_BASE_H
#define P2K_EP3_BASE_H

#include "P2K_SDK_Base.h"

#ifdef __cplusplus
extern "C" {
#endif /* __cplusplus */

// TODO: Check this one.
//#define EP3_BIN_LDR_NAME               "ep3.bin"
#define EP3_ELF_LDR_NAME               "ep3.ldr"
#define EP3_ELF_DEF_NAME               "ep3.def"
// TODO: Check this one.
//#define EP3_ELF_LDR_LIB_NAME           "ep3.so"
#define EP3_ELF_LDR_CFG_NAME           "ep3.cfg"
#define EP3_ELF_LDR_LOG_NAME           "ep3.log"

#define BSG_STRUCT_NAME                "ep3/bsg"

#define BSG_MAX_FILE_PATH_LENGTH                           (48)
#define BSG_MAX_FILE_NAME_LENGTH                           (32)
#define BSG_MAX_DIR_PATH_LENGTH                            (16)
#define BSG_MAX_ARGS_LENGTH                                (48)

// TODO: Перевести HEX в DEC и добавить в комментарии.
enum tagEP3_STATUS_T {
	STATUS_EP3_OK                                          = 0x00000000,
	STATUS_EP3_FAIL                                        = 0x00000001,
	STATUS_EP3_OK_FREE_MEMORY                              = 0x00000002,

	STATUS_API_OK                                          = 0x00001000,
	STATUS_API_FAIL                                        = 0x00001001,

	STATUS_BSG_OK                                          = 0x00002000,
	STATUS_BSG_FAIL                                        = 0x00002001,
	STATUS_BSG_FAIL_ARGS_NULL                              = 0x00002002,
	STATUS_BSG_FAIL_ARGS_EMPTY                             = 0x00002003,
	STATUS_BSG_FAIL_ARGS_WRONG                             = 0x00002004,
	STATUS_BSG_FAIL_REGISTER                               = 0x00002005,
	STATUS_BSG_FAIL_CANT_ALLOCATE                          = 0x00002006,

	STATUS_BNE_OK                                          = 0x00003000,
	STATUS_BNE_FAIL                                        = 0x00003001,

	STATUS_BIN_OK                                          = 0x00004000,
	STATUS_BIN_FAIL                                        = 0x00004001,
	STATUS_BIN_FAIL_ARGS_NULL                              = 0x00004002,
	STATUS_BIN_FAIL_ARGS_EMPTY                             = 0x00004003,
	STATUS_BIN_FAIL_ARGS_WRONG                             = 0x00004004,

	STATUS_CFG_OK                                          = 0x00005000,
	STATUS_CFG_FAIL                                        = 0x00005001,
	STATUS_CFG_OK_PARSE                                    = 0x00005002,
	STATUS_CFG_FAIL_ARGS_NULL                              = 0x00005003,
	STATUS_CFG_FAIL_ARGS_EMPTY                             = 0x00005004,
	STATUS_CFG_FAIL_ARGS_WRONG                             = 0x00005005,
	STATUS_CFG_FAIL_PARSE_TOKEN_EMPTY                      = 0x00005006,
	STATUS_CFG_FAIL_PARSE_LIBPATH                          = 0x00005007,
	STATUS_CFG_FAIL_PARSE_AUTORUN                          = 0x00005008,
	STATUS_CFG_FAIL_PARSE_AUTORUN_IS_FULL                  = 0x00005009,
	STATUS_CFG_FAIL_PARSE_LOAD_ADDR_NULL                   = 0x0000500A,
	STATUS_CFG_FAIL_SIZE                                   = 0x0000500B,
	STATUS_CFG_FAIL_VALUE_UNKNOWN                          = 0x0000500C,
	STATUS_CFG_FAIL_OPTION_FORMAT                          = 0x0000500D,
	STATUS_CFG_FAIL_CANT_ALLOCATE                          = 0x0000500E,

	STATUS_DEF_OK                                          = 0x00006000,
	STATUS_DEF_FAIL                                        = 0x00006001,
	STATUS_DEF_OK_PARSE                                    = 0x00006002,
	STATUS_DEF_FAIL_ARGS_NULL                              = 0x00006003,
	STATUS_DEF_FAIL_ARGS_EMPTY                             = 0x00006004,
	STATUS_DEF_FAIL_ARGS_WRONG                             = 0x00006005,
	STATUS_DEF_FAIL_LIB_EMPTY                              = 0x00006006,
	STATUS_DEF_FAIL_LIB_COLLISION                          = 0x00006007,
	STATUS_DEF_FAIL_LIB_FULL                               = 0x00006008,
	STATUS_DEF_FAIL_LIB_SYM_NOT_FOUND                      = 0x00006009,
	STATUS_DEF_FAIL_PARSE_HEADER                           = 0x0000600A,
	STATUS_DEF_FAIL_PARSE_HEADER_PFW                       = 0x0000600B,
	STATUS_DEF_FAIL_PARSE_HEADER_VER                       = 0x0000600C,
	STATUS_DEF_FAIL_PARSE_HEADER_CPU                       = 0x0000600D,
	STATUS_DEF_FAIL_PARSE_SYM_FORMAT                       = 0x0000600E,
	STATUS_DEF_FAIL_CANT_ALLOCATE                          = 0x0000600F,

	STATUS_ENT_OK                                          = 0x00007000,
	STATUS_ENT_FAIL                                        = 0x00007001,
	STATUS_ENT_FAIL_ARGS_NULL                              = 0x00007002,
	STATUS_ENT_FAIL_ARGS_EMPTY                             = 0x00007003,
	STATUS_ENT_FAIL_ARGS_WRONG                             = 0x00007004,

	STATUS_ELF_OK                                          = 0x00008000,
	STATUS_ELF_FAIL                                        = 0x00008001,
	STATUS_ELF_FAIL_ARGS_NULL                              = 0x00008002,
	STATUS_ELF_FAIL_ARGS_EMPTY                             = 0x00008003,
	STATUS_ELF_FAIL_ARGS_WRONG                             = 0x00008004,
	STATUS_ELF_FAIL_EHDR_READ                              = 0x00008005,
	STATUS_ELF_FAIL_EHDR_SEEK                              = 0x00008006,
	STATUS_ELF_FAIL_EHDR_MAGIC                             = 0x00008007,
	STATUS_ELF_FAIL_EHDR_BITNESS                           = 0x00008008,
	STATUS_ELF_FAIL_EHDR_ENDIANNESS                        = 0x00008009,
	STATUS_ELF_FAIL_EHDR_VERSION                           = 0x0000800A,
	STATUS_ELF_FAIL_EHDR_ABI                               = 0x0000800B,
	STATUS_ELF_FAIL_EHDR_ABI_VERSION                       = 0x0000800C,
	STATUS_ELF_FAIL_EHDR_TYPE                              = 0x0000800D,
	STATUS_ELF_FAIL_EHDR_MACHINE                           = 0x0000800E,
	STATUS_ELF_FAIL_EHDR_SIZE                              = 0x0000800F,
	STATUS_ELF_FAIL_EHDR_SIZE_PHDR                         = 0x00008010,
	STATUS_ELF_FAIL_EHDR_SIZE_SHDR                         = 0x00008011,
	STATUS_ELF_FAIL_EHDR_OFFSET_PHDR                       = 0x00008012,
	STATUS_ELF_FAIL_FLAVOR                                 = 0x00008013,
	STATUS_ELF_FAIL_PHDR_CANT_ALLOCATE                     = 0x00008014,
	STATUS_ELF_FAIL_PHDR_CANT_SEEK                         = 0x00008015,
	STATUS_ELF_FAIL_PHDR_CANT_READ                         = 0x00008016,
	STATUS_ELF_FAIL_TOO_SMALL                              = 0x00008017,
	STATUS_ELF_FAIL_ADDR_NULL                              = 0x00008018,
	STATUS_ELF_FAIL_ADDR_UNALIGNED                         = 0x00008019,
	STATUS_ELF_FAIL_CANT_ALLOCATE                          = 0x0000801A,
	STATUS_ELF_FAIL_CANT_CLONE_MEMORY                      = 0x0000801B,
	STATUS_ELF_FAIL_PT_DYNAMIC                             = 0x0000801C,
	STATUS_ELF_FAIL_RELA_SIZE                              = 0x0000801D,

	STATUS_ESO_OK                                          = 0x00009000,
	STATUS_ESO_FAIL                                        = 0x00009001,
	STATUS_ESO_FAIL_ARGS_NULL                              = 0x00009002,
	STATUS_ESO_FAIL_ARGS_EMPTY                             = 0x00009003,
	STATUS_ESO_FAIL_ARGS_WRONG                             = 0x00009004,
	STATUS_ESO_FAIL_BASE_GLOBAL                            = 0x00009005,
	STATUS_ESO_FAIL_NOT_FOUND                              = 0x00009006,
	STATUS_ESO_FAIL_TOO_MANY_LIBS                          = 0x00009007,
	STATUS_ESO_FAIL_TOO_MANY_ELFS                          = 0x00009008,
	STATUS_ESO_FAIL_EHDR_READ                              = 0x00009009,
	STATUS_ESO_FAIL_NEEDED_LOAD                            = 0x0000900A,
	STATUS_ESO_FAIL_NOT_ACTIVE                             = 0x0000900B,
	STATUS_ESO_FAIL_FLAVOR                                 = 0x0000900C,
	STATUS_ESO_FAIL_NOT_LIB                                = 0x0000900D,
	STATUS_ESO_FAIL_CANT_ALLOCATE                          = 0x0000900E,

	STATUS_ENV_OK                                          = 0x0000A000,
	STATUS_ENV_FAIL                                        = 0x0000A001,
	STATUS_ENV_FAIL_ARGS_NULL                              = 0x0000A002,
	STATUS_ENV_FAIL_ARGS_EMPTY                             = 0x0000A003,
	STATUS_ENV_FAIL_ARGS_WRONG                             = 0x0000A004,
	STATUS_ENV_FAIL_NOT_FOUND                              = 0x0000A005,
	STATUS_ENV_FAIL_FULL                                   = 0x0000A006,
	STATUS_ENV_FAIL_CANT_ALLOCATE                          = 0x0000A007,

	STATUS_EVT_OK                                          = 0x0000B000,
	STATUS_EVT_FAIL                                        = 0x0000B001,
	STATUS_EVT_FAIL_ARGS_NULL                              = 0x0000B002,
	STATUS_EVT_FAIL_ARGS_EMPTY                             = 0x0000B003,
	STATUS_EVT_FAIL_ARGS_WRONG                             = 0x0000B004,
	STATUS_EVT_FAIL_CANT_ALLOCATE                          = 0x0000B005,

	STATUS_ECM_OK                                          = 0x0000C000,
	STATUS_ECM_FAIL                                        = 0x0000C001,
	STATUS_ECM_FAIL_ARGS_NULL                              = 0x0000C002,
	STATUS_ECM_FAIL_ARGS_EMPTY                             = 0x0000C003,
	STATUS_ECM_FAIL_ARGS_WRONG                             = 0x0000C004,
	STATUS_ECM_FAIL_NOT_FOUND                              = 0x0000C005,
	STATUS_ECM_FAIL_NOT_INITIALIZED                        = 0x0000C006,
	STATUS_ECM_FAIL_ALREADY_REGISTERED                     = 0x0000C007,
	STATUS_ECM_FAIL_FULL                                   = 0x0000C008,
	STATUS_ECM_FAIL_CANT_ALLOCATE                          = 0x0000C009,

	STATUS_FST_OK                                          = 0x0000D000,
	STATUS_FST_FAIL                                        = 0x0000D001,
	STATUS_FST_FAIL_ARGS_NULL                              = 0x0000D002,
	STATUS_FST_FAIL_ARGS_EMPTY                             = 0x0000D003,
	STATUS_FST_FAIL_ARGS_WRONG                             = 0x0000D004,
	STATUS_FST_FAIL_ADDR_UNALIGNED                         = 0x0000D005,
	STATUS_FST_FAIL_FILE_TOO_SMALL_OR_NOT_EXIST            = 0x0000D006,
	STATUS_FST_FAIL_FILE_TOO_LARGE                         = 0x0000D007,
	STATUS_FST_FAIL_FILE_PATH_LENGTH                       = 0x0000D008,
	STATUS_FST_FAIL_FILE_NAME_LENGTH                       = 0x0000D009,
	STATUS_FST_FAIL_FILE_NOT_FOUND                         = 0x0000D00A,
	STATUS_FST_FAIL_DIR_PATH_LENGTH                        = 0x0000D00B,
	STATUS_FST_FAIL_FILE_CANT_OPEN                         = 0x0000D00C,
	STATUS_FST_FAIL_FILE_CANT_READ                         = 0x0000D00D,
	STATUS_FST_FAIL_FILE_CANT_WRITE                        = 0x0000D00E,
	STATUS_FST_FAIL_FILE_CANT_CLONE_MEMORY                 = 0x0000D00F,
	STATUS_FST_FAIL_CANT_ALLOCATE                          = 0x0000D010,

	STATUS_TAR_OK                                          = 0x0000E000,
	STATUS_TAR_FAIL                                        = 0x0000E001,
	STATUS_TAR_FAIL_ARGS_NULL                              = 0x0000E002,
	STATUS_TAR_FAIL_ARGS_EMPTY                             = 0x0000E003,
	STATUS_TAR_FAIL_ARGS_WRONG                             = 0x0000E004,
	STATUS_TAR_FAIL_PORT_NOT_FOUND                         = 0x0000E005,
	STATUS_TAR_FAIL_MESSAGE_CANT_CREATE                    = 0x0000E006,
	STATUS_TAR_FAIL_MESSAGE_CANT_SEND                      = 0x0000E007,

	STATUS_VWR_OK                                          = 0x0000F000,
	STATUS_VWR_FAIL                                        = 0x0000F001,
	STATUS_VWR_FAIL_ARGS_NULL                              = 0x0000F002,
	STATUS_VWR_FAIL_ARGS_EMPTY                             = 0x0000F003,
	STATUS_VWR_FAIL_ARGS_WRONG                             = 0x0000F004,
	STATUS_VWR_FAIL_SEND_EVENT                             = 0x0000F005,
};
typedef INT32                                              EP3_STATUS_T;

typedef struct tagCFG_GEN_T CFG_GEN_T;
typedef struct tagENV_VAR_T ENV_VAR_T;
typedef struct tagEVT_BSG_T EVT_BSG_T;
typedef struct tagDEF_LIB_T DEF_LIB_T;
typedef struct tagECM_LST_T ECM_LST_T;
typedef struct tagESO_TBL_T ESO_TBL_T;

typedef struct tagBASE_GLOBAL_T {
	CFG_GEN_T *cfg;
	ENV_VAR_T *env;
	EVT_BSG_T *evb;
	DEF_LIB_T *def;
	ECM_LST_T *ecm;
	ESO_TBL_T *eso;
	// API_FUN_T *api;
} BASE_GLOBAL_T;

EP3_EXTERNAL const BASE_GLOBAL_T *BSG_Base_Global(void);
EP3_EXTERNAL EP3_STATUS_T BSG_Base_Global_Init(BASE_GLOBAL_T **bsg);

#if defined(FTR_HOST_BUILD)

EP3_INTERNAL EP3_STATUS_T BSG_Base_Global_Register(const BASE_GLOBAL_T *bsg);

EP3_INTERNAL const BASE_GLOBAL_T *BSG_Base_Global_Host(BOOL free_it);

#endif /* FTR_HOST_BUILD */

#ifdef __cplusplus
}
#endif /* __cplusplus */

#endif /* !P2K_EP3_BASE_H */
