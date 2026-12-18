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

#define BSG_STRUCT_NAME        "ep3/bsg"

// TODO: Перевести HEX в DEC и добавить в комментарии.
enum tagEP3_STATUS_T {
	STATUS_BSG_OK                                          = 0x00001000,
	STATUS_BSG_FAIL_REGISTER_STRUCT_NAME                   = 0x00001001,

	STATUS_BIN_OK                                          = 0x00002000,
	STATUS_BIN_FAIL_ARGS_NULL                              = 0x00002001,
	STATUS_BIN_FAIL_ARGS_EMPTY                             = 0x00002002,
	STATUS_BIN_FAIL_ARGS_WRONG                             = 0x00002003,
	STATUS_BIN_FAIL_LOAD_FILE                              = 0x00002004,
	STATUS_BIN_FAIL_REGISTER                               = 0x00002005,
	STATUS_BIN_FAIL_DEREGISTER                             = 0x00002006,

	STATUS_EXE_OK                                          = 0x00001000,
	STATUS_EXE_FREE_MEMORY                                 = 0x00001001,

	STATUS_CFG_OK                                          = 0x00003000,
	STATUS_CFG_OK_PARSE                                    = 0x00003001,
	STATUS_CFG_FAIL_ARGS_NULL                              = 0x00003002,
	STATUS_CFG_FAIL_ARGS_EMPTY                             = 0x00003003,
	STATUS_CFG_FAIL_ARGS_WRONG                             = 0x00003004,
	STATUS_CFG_FAIL_PARSE_TOKEN_EMPTY                      = 0x00003005,
	STATUS_CFG_FAIL_PARSE_LIBPATH                          = 0x00003006,
	STATUS_CFG_FAIL_PARSE_AUTORUN                          = 0x00003007,
	STATUS_CFG_FAIL_PARSE_AUTORUN_IS_FULL                  = 0x00003008,
	STATUS_CFG_FAIL_PARSE_LOAD_ADDR_NULL                   = 0x00003009,
	STATUS_CFG_FAIL_SIZE                                   = 0x0000300A,
	STATUS_CFG_FAIL_VALUE_UNKNOWN                          = 0x0000300B,
	STATUS_CFG_FAIL_OPTION_FORMAT                          = 0x0000300C,
	STATUS_CFG_FAIL_CANT_ALLOCATE                          = 0x0000300D,

	STATUS_DEF_OK                                          = 0x00004000,
	STATUS_DEF_FAIL                                        = 0x00004001,
	STATUS_DEF_OK_PARSE                                    = 0x00004002,
	STATUS_DEF_FAIL_ARGS_NULL                              = 0x00004003,
	STATUS_DEF_FAIL_ARGS_EMPTY                             = 0x00004004,
	STATUS_DEF_FAIL_ARGS_WRONG                             = 0x00004005,
	STATUS_DEF_FAIL_LIB_EMPTY                              = 0x00004006,
	STATUS_DEF_FAIL_LIB_COLLISION                          = 0x00004007,
	STATUS_DEF_FAIL_LIB_FULL                               = 0x00004008,
	STATUS_DEF_FAIL_LIB_SYM_NOT_FOUND                      = 0x00004009,
	STATUS_DEF_FAIL_PARSE_HEADER                           = 0x0000400A,
	STATUS_DEF_FAIL_PARSE_HEADER_PFW                       = 0x0000400B,
	STATUS_DEF_FAIL_PARSE_HEADER_VER                       = 0x0000400C,
	STATUS_DEF_FAIL_PARSE_HEADER_CPU                       = 0x0000400D,
	STATUS_DEF_FAIL_PARSE_SYM_FORMAT                       = 0x0000400E,

	STATUS_ENV_OK                                          = 0x00009000,
	STATUS_ENV_FAIL                                        = 0x00009001,
	STATUS_ENV_FAIL_ARGS_NULL                              = 0x00009002,
	STATUS_ENV_FAIL_ARGS_EMPTY                             = 0x00009003,
	STATUS_ENV_FAIL_NOT_FOUND                              = 0x00009004,
	STATUS_ENV_FAIL_FULL                                   = 0x00009005,
	STATUS_ENV_FAIL_CANT_ALLOC                             = 0x00009006,

	STATUS_ECM_OK                                          = 0x0000A000,
	STATUS_ECM_FAIL                                        = 0x0000A001,
	STATUS_ECM_FAIL_ARGS_NULL                              = 0x0000A002,
	STATUS_ECM_FAIL_ARGS_EMPTY                             = 0x0000A003,
	STATUS_ECM_FAIL_ARGS_WRONG                             = 0x0000A004,
	STATUS_ECM_FAIL_NOT_FOUND                              = 0x0000A005,
	STATUS_ECM_FAIL_NOT_INITIALIZED                        = 0x0000A006,
	STATUS_ECM_FAIL_ALREADY_REGISTERED                     = 0x0000A007,
	STATUS_ECM_FAIL_FULL                                   = 0x0000A008,

	STATUS_FST_OK                                          = 0x0000B000,
	STATUS_FST_FAIL_ARGS_NULL                              = 0x0000B001,
	STATUS_FST_FAIL_ARGS_EMPTY                             = 0x0000B002,
	STATUS_FST_FAIL_ARGS_WRONG                             = 0x0000B003,
	STATUS_FST_FAIL_ADDR_UNALIGNED                         = 0x0000B004,
	STATUS_FST_FAIL_FILE_TOO_SMALL_OR_NOT_EXIST            = 0x0000B005,
	STATUS_FST_FAIL_FILE_TOO_LARGE                         = 0x0000B006,
	STATUS_FST_FAIL_FILE_PATH_LENGTH                       = 0x0000B007,
	STATUS_FST_FAIL_FILE_NAME_LENGTH                       = 0x0000B008,
	STATUS_FST_FAIL_DIR_PATH_LENGTH                        = 0x0000B009,
	STATUS_FST_FAIL_FILE_CANT_OPEN                         = 0x0000B00A,
	STATUS_FST_FAIL_FILE_CANT_READ                         = 0x0000B00B,
	STATUS_FST_FAIL_FILE_CANT_WRITE                        = 0x0000B00C,
	STATUS_FST_FAIL_FILE_CANT_ALLOCATE                     = 0x0000B00D,
	STATUS_FST_FAIL_FILE_CANT_CLONE_MEMORY                 = 0x0000B00E,

	STATUS_TAR_OK                                          = 0x0000C000,
	STATUS_TAR_FAIL_ARGS_NULL                              = 0x0000C001,
	STATUS_TAR_FAIL_ARGS_EMPTY                             = 0x0000C002,
	STATUS_TAR_FAIL_ARGS_WRONG                             = 0x0000C003,
	STATUS_TAR_FAIL_PORT_NOT_FOUND                         = 0x0000C004,
	STATUS_TAR_FAIL_MESSAGE_CANT_CREATE                    = 0x0000C005,
	STATUS_TAR_FAIL_MESSAGE_CANT_SEND                      = 0x0000C006,

	STATUS_APV_OK                                          = 0x0000D000,
	STATUS_APV_FAIL_ARGS_NULL                              = 0x0000D001,
	STATUS_APV_FAIL_ARGS_EMPTY                             = 0x0000D002,
	STATUS_APV_FAIL_SEND_EVENT                             = 0x0000D003,
};
typedef signed int                                         EP3_STATUS_T;

typedef struct tagENV_VAR_T ENV_VAR_T;
typedef struct tagEVT_BSG_T EVT_BSG_T;
typedef struct tagDEF_LIB_T DEF_LIB_T;
typedef struct tagECM_LST_T ECM_LST_T;

typedef struct tagBASE_GLOBAL_T {
	ENV_VAR_T *env;
	EVT_BSG_T *evb;
	DEF_LIB_T *def;
	ECM_LST_T *ecm;
} BASE_GLOBAL_T;

EP3_EXTERNAL EP3_STATUS_T BSG_Base_Global_Register(const BASE_GLOBAL_T *bsg_base_global);

EP3_EXTERNAL const BASE_GLOBAL_T *BSG_Base_Global(void);

// TODO: Move it to some other file?
enum tagLOAD_MODE_T {
	LOAD_MODE_NONE,
	LOAD_MODE_ALLOC,
	LOAD_MODE_CLONE
};
typedef UINT16                          LOAD_MODE_T;


/*
 * EXL, 15-Nov-2026:
 *
 * Структура аргументов, которые передаются как функции загрузчиков бинарных
 * исполняемых файлов, так и в их точку входа.
 *
 *     fpath               - Указатель на путь до файла бинарного образа.
 *     wargs               - Указатель на массив различных аргументов.
 *     load_addr           - Оригинальный адрес загрузки бинарного образа.
 *                           Именно его нужно использовать при освобождении
 *                           памяти вручную если он не фиксированный.
 *     file_addr           - Выровненный адрес с применённым битом если нужно.
 *                           Именно на этот адрес нужно выполнять jump.
 *     save_addr           - Адрес сохранённого клонированного блока памяти.
 *                           Если `NULL_ADDR`, то блок не был выделен.
 *     load_size           - Размер блока, необходимо знать, чтобы восстановить
 *                           скопированный блок памяти обратно.
 *     file_size           - Размер самого файла, который может быть меньше блока
 *                           выделенной памяти.
 *     mem_mode            - Режим, указывающий на то, что нужно освободить или выделить
 *                           специфические блоки памяти.
 *                               MEM_MODE_NONE - Ничего не нужно освобождать и выделять.
 *                               MEM_MODE_ALLOC - Под бинарный образ была выделена память.
 *                               MEM_MODE_CLONE - Под бинарный образ была скопирована память.
 *                           память сохранённого клонированного блока.
 *     load_addr_alloc     - Флаг, указывающий на то, что нужно освободить или выделить
 *                           память под бинарный образ.
 *     set_addr_bit        - Флаг, указывающий на то, что адрес `file_addr` нужно
 *                           сделать нечётным. Либо на то, что адрес был сделан нечётным.
 *     register_binary     - Флаг, указывающий на то, что исполняемый файл должен быть
 *                           зарегистрирован в системе.
 */

#define BSG_MAX_FILE_PATH_LENGTH                          (48)
#define BSG_MAX_FILE_NAME_LENGTH                          (32)
#define BSG_MAX_DIR_PATH_LENGTH                           (16)
#define BSG_MAX_ARGS_LENGTH                               (48)

typedef struct tagLOAD_ARGS_T {
	WCHAR fpath[BSG_MAX_FILE_PATH_LENGTH];
	WCHAR fname[BSG_MAX_FILE_NAME_LENGTH];
	WCHAR dpath[BSG_MAX_DIR_PATH_LENGTH];
	WCHAR wargs[BSG_MAX_ARGS_LENGTH];
	ADDR load_addr;
	ADDR save_addr;
	UINT32 load_size;
	UINT32 min_size;
	UINT32 max_size;
	LOAD_MODE_T load_mode;
	BOOL bit_addr;
	BOOL register_it;
} LOAD_ARGS_T;

#ifdef __cplusplus
}
#endif /* __cplusplus */

#endif /* !P2K_EP3_BASE_H */
