#ifndef P2K_EP3_MEMORY_H
#define P2K_EP3_MEMORY_H

#include "P2K_SDK_Base.h"

#include "P2K_EP3_Base.h"

#ifdef __cplusplus
extern "C" {
#endif /* __cplusplus */

#define MEM_MEMORY_SIZE_TOO_SMALL      (32)

/*
 * EXL, 15-Nov-2026:
 *
 * Функции для аллокации и освобождения памяти, поведение которых
 * настраивается на этапе компиляции.
 */
EP3_EXTERNAL void *MEM_Alloc(UINT32 size);
EP3_EXTERNAL void *MEM_Free(void *addr);

/*
 * EXL, 15-Nov-2026:
 *
 * Функция клонирования блока памяти. Аллоцирует новый блок памяти.
 * Копирует туда память из источника нужным размером и возвращает
 * адрес на новый блок.
 */
EP3_EXTERNAL void *MEM_Clone(const void *src_addr, SIZE_T size);

/*
 * EXL, 15-Nov-2026:
 *
 * Функция восстановления блока памяти. Копирует память блока `src_addr` в
 * блок `dst_addr`, освобождает блок `src_addr` и возвращает адрес на
 * восстановленный блок памяти.
 */
EP3_EXTERNAL void *MEM_Restore(void *dst_addr, void *src_addr, SIZE_T size);

#ifdef __cplusplus
}
#endif /* __cplusplus */

#endif /* !P2K_EP3_MEMORY_H */
