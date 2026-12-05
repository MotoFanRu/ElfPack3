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

// TODO: Move it to other things.
// #define FILE_SIZE_TOO_SMALL            (32)
// #define MEMORY_SIZE_TOO_SMALL          (32)

#define EP3_GLOBAL_BASE                "ep3/glb"

typedef struct tagEP3_BASE_T {
	UINT16 max_def;
	UINT32 lib_addr;
} EP3_BASE_T;

// TODO: Перевести HEX в DEC и добавить в комментарии.
enum tagEP3_STATUS_T {
	// STATUS_OK                                              = 0x00000000,
	// STATUS_FAIL                                            = 0x00000001,

	STATUS_BIN_OK                                          = 0x00001000,
	STATUS_BIN_FAIL                                        = 0x00001001,
	STATUS_BIN_FAIL_ARGS_NULL                              = 0x00001002,
	STATUS_BIN_FAIL_ARGS_EMPTY                             = 0x00001003,
	STATUS_BIN_FAIL_ARGS_WRONG                             = 0x00001004,
	STATUS_BIN_FAIL_LOAD_FILE                              = 0x00001005,
	STATUS_BIN_FREE_MEMORY                                 = 0x00001006,

	STATUS_TAR_OK                                          = 0x00002000,
	STATUS_TAR_FAIL                                        = 0x00002001,
	STATUS_TAR_FAIL_ARGS_NULL                              = 0x00002002,
	STATUS_TAR_FAIL_ARGS_EMPTY                             = 0x00002003,
	STATUS_TAR_FAIL_ARGS_WRONG                             = 0x00002004,
	STATUS_TAR_FAIL_PORT_NOT_FOUND                         = 0x00002005,
	STATUS_TAR_FAIL_MESSAGE_CANT_CREATE                    = 0x00002006,
	STATUS_TAR_FAIL_MESSAGE_CANT_SEND                      = 0x00002007,

	STATUS_APV_OK                                          = 0x00002000,
	STATUS_APV_FAIL                                        = 0x00002001,
	STATUS_APV_FAIL_ARGS_NULL                              = 0x00002002,
	STATUS_APV_FAIL_ARGS_EMPTY                             = 0x00002003,
	STATUS_APV_FAIL_SEND_EVENT                             = 0x00002004,

	STATUS_FS_OK                                           = 0x00003000,
	STATUS_FS_FAIL                                         = 0x00003001,
	STATUS_FS_FAIL_ARGS_NULL                               = 0x00003002,
	STATUS_FS_FAIL_ARGS_EMPTY                              = 0x00003003,
	STATUS_FS_FAIL_ARGS_WRONG                              = 0x00003004,
	STATUS_FS_FAIL_ADDR_UNALIGNED                          = 0x00003005,
	STATUS_FS_FAIL_FILE_NOT_FOUND                          = 0x00003006,
	STATUS_FS_FAIL_FILE_CANT_OPEN                          = 0x00003007,
	STATUS_FS_FAIL_FILE_CANT_READ                          = 0x00003008,
	STATUS_FS_FAIL_FILE_CANT_ALLOCATE                      = 0x00003009,
	STATUS_FS_FAIL_FILE_CANT_CLONE_MEMORY                  = 0x0000300A,

	RESULT_DEF_OK = 0xA000,
	RESULT_DEF_FAIL,
	RESULT_DEF_FAIL_NULL_ARG,
	RESULT_DEF_FAIL_EMPTY_STRING,
	RESULT_DEF_FAIL_WRONG_ARG,
	RESULT_DEF_FAIL_WRONG_LINE,
	RESULT_DEF_FAIL_WRONG_LENGTH,
	RESULT_DEF_FAIL_WRONG_PHONE,
	RESULT_DEF_FAIL_WRONG_FIRMWARE,
	RESULT_DEF_FAIL_WRONG_VERSION,
	RESULT_DEF_FAIL_WRONG_CPU,
	RESULT_DEF_FAIL_WRONG_SYMBOL_FORMAT,
	RESULT_DEF_FAIL_WRONG_RANGE,
	RESULT_DEF_FAIL_WRONG_HEADER_PFW,
	RESULT_DEF_FAIL_WRONG_HEADER_VER,
	RESULT_DEF_FAIL_WRONG_HEADER_CPU,
	RESULT_DEF_FAIL_SYMBOL_NOT_FOUND,
	RESULT_DEF_FAIL_SYMBOL_PARSE_ERROR,
	RESULT_DEF_FAIL_SYMBOL_CANT_ADD,
	RESULT_DEF_FAIL_LIBRARY_FULL,
	RESULT_DEF_FAIL_LIBRARY_NOT_INITIALIZED,
	RESULT_DEF_FAIL_LIBRARY_ALREADY_INITIALIZED,
	RESULT_DEF_FAIL_LIBRARY_FILE_NOT_FOUND,
	RESULT_DEF_FAIL_LIBRARY_TOO_SMALL,
	RESULT_DEF_FAIL_LIBRARY_CANT_INIT,
	RESULT_DEF_FAIL_LIBRARY_CANT_OPEN,
	RESULT_DEF_FAIL_LIBRARY_CANT_PARSE,
	RESULT_DEF_FAIL_LIBRARY_CANT_ALLOCATE,
	RESULT_DEF_FAIL_LIBRARY_CANT_ALLOCATE_BUFFER,
	RESULT_DEF_FAIL_LIBRARY_CANT_READ_TO_BUFFER,
	RESULT_DEF_FAIL_LIBRARY_CANT_FIND_SU_HANDLE,
	RESULT_DEF_FAIL_SEPARATOR_NOT_FOUND,
	RESULT_DEF_FAIL_SEPARATOR_AT_START,
	RESULT_DEF_FAIL_COLLISION_FOUND,
	RESULT_DEF_FAIL_SORT_CHECK,

	RESULT_CFG_OK = 0xB000,
	STATUS_CFG_OK = 0xB000,
	RESULT_CFG_FAIL,
	RESULT_CFG_FAIL_NULL_ARG,
	RESULT_CFG_FAIL_EMPTY_STRING,
	RESULT_CFG_FAIL_LIBPATH_CANNOT_PARSE,
	RESULT_CFG_FAIL_AUTORUN_WITH_NO_PATH,
	RESULT_CFG_FAIL_AUTORUN_EVENT_IS_NULL,
	RESULT_CFG_FAIL_AUTORUN_CANNOT_PARSE,
	RESULT_CFG_FAIL_LOAD_ADDR_IS_NULL,
	RESULT_CFG_FAIL_FILE_NOT_FOUND,
	RESULT_CFG_FAIL_FILE_TOO_SMALL,
	RESULT_CFG_FAIL_FILE_TOO_LONG_NAME,
	RESULT_CFG_FAIL_FILE_CANT_OPEN,
	RESULT_CFG_FAIL_FILE_CANT_ALLOCATE_BUFFER,
	RESULT_CFG_FAIL_FILE_CANT_READ_TO_BUFFER,
	RESULT_CFG_FAIL_FILE_CANT_PARSE,
};
typedef signed int                     EP3_STATUS_T;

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
typedef struct tagLOAD_ARGS_T {
	const WCHAR *fpath;
	const WCHAR *wargs;
	ADDR load_addr;
	ADDR save_addr;
	UINT32 load_size;
	LOAD_MODE_T load_mode;
	BOOL bit_addr;
	BOOL register_it;
} LOAD_ARGS_T;

#ifdef __cplusplus
}
#endif /* __cplusplus */

#endif /* !P2K_EP3_BASE_H */
