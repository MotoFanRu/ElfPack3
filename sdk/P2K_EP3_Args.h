#ifndef P2K_EP3_ARGS_H
#define P2K_EP3_ARGS_H

#include "P2K_SDK_Base.h"
#include "P2K_AFW.h"
#include "P2K_AFW_Event.h"

#include "P2K_EP3_Base.h"

#ifdef __cplusplus
extern "C" {
#endif /* __cplusplus */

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
	WCHAR fpath[BSG_MAX_FILE_PATH_LENGTH];
	WCHAR fname[BSG_MAX_FILE_NAME_LENGTH];
	WCHAR dpath[BSG_MAX_DIR_PATH_LENGTH];
	WCHAR wargs[BSG_MAX_ARGS_LENGTH];
	ADDR load_addr;
	ADDR save_addr;
	UINT32 load_size;
	UINT32 min_size;
	UINT32 max_size;
	AFW_EVENT_CODE_T ev_base;
	LOAD_MODE_T load_mode;
	BOOL bit_addr;
	BOOL register_it;
} LOAD_ARGS_T;

typedef struct tagEXEC_ARGS_T {
	LOAD_ARGS_T largs;
	APP_INSTANCE_DATA_T *appi;
} EXEC_ARGS_T;

typedef struct tagTASK_ARGS_T {
	const char *port_name;
	ADDR func_addr;
	ADDR args_addr;
} TASK_ARGS_T;

#ifdef __cplusplus
}
#endif /* __cplusplus */

#endif /* !P2K_EP3_ARGS_H */
