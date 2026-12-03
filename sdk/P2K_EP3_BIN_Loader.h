#ifndef P2K_EP3_BIN_LOADER_H
#define P2K_EP3_BIN_LOADER_H

#include "P2K_SDK_Base.h"

#include "P2K_EP3_Base.h"

#ifdef __cplusplus
extern "C" {
#endif /* __cplusplus */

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
 *     set_addr_bit        - Флаг, указывающий на то, что адрес `file_addr` нужно
 *                           сделать нечётным. Либо на то, что адрес был сделан нечётным.
 *     save_addr_alloc     - Флаг, указывающий на то, что нужно освободить или выделить
 *                           память сохранённого клонированного блока.
 *     load_addr_alloc     - Флаг, указывающий на то, что нужно освободить или выделить
 *                           память выделенную под бинарный образ.
 *     register_binary     - Флаг, указывающий на то, что исполняемый файл должен быть
 *                           зарегистрирован в системе.
 */
typedef struct tagBIN_ARGS_T {
	const WCHAR *fpath;
	const WCHAR *wargs;
	ADDR *load_addr;
	ADDR *file_addr;
	ADDR *save_addr;
	UINT32 load_size;
	UINT32 file_size;
	BOOL set_addr_bit;
	BOOL load_addr_alloc;
	BOOL save_addr_alloc;
	BOOL register_binary;
} BIN_ARGS_T;

/*
 * EXL, 15-Nov-2026:
 *
 * Функции загрузки бинарного образа в память и переход к его исполнению.
 */
EP3_PUBLIC_API EP3_STATUS_T EP3_API_BIN_Jump(BIN_ARGS_T *args);
EP3_PUBLIC_API EP3_STATUS_T EP3_API_BIN_Load(BIN_ARGS_T *args);
EP3_PUBLIC_API EP3_STATUS_T EP3_API_BIN_Unload(BIN_ARGS_T *args);

/*
 * EXL, 15-Nov-2026:
 *
 * Функция клонирования блока памяти. Аллоцирует новый блок памяти.
 * Копирует туда память из источника нужным размером и возвращает
 * адрес на новый блок.
 */
extern void *EP3_API_BIN_Clone_Memory(const void *src_addr, SIZE_T size);

/*
 * EXL, 15-Nov-2026:
 *
 * Функция восстановления блока памяти. Копирует память блока `src_addr` в
 * блок `dst_addr`, освобождает блок `src_addr` и возвращает адрес на
 * восстановленный блок памяти.
 */
extern void *EP3_API_BIN_Restore_Memory(void *dst_addr, void *src_addr, SIZE_T size);

/*
 * EXL, 15-Nov-2026:
 *
 * Функция точки входа бинарного образа, при возвращении результата
 * исполнения `STATUS_BIN_FREE_MEMORY` автоматически освобождает память и
 * восстанавливает клонированные блоки.
 */
typedef EP3_STATUS_T (* EP3_BIN_LOADER_ROUTINE_T)(BIN_ARGS_T *args);

#ifdef __cplusplus
}
#endif /* __cplusplus */

#endif /* !P2K_EP3_BIN_LOADER_H */
