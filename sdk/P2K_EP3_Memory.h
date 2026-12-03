#ifndef P2K_EP3_MEMORY_H
#define P2K_EP3_MEMORY_H

#include "P2K_SDK_Base.h"

#ifdef __cplusplus
extern "C" {
#endif /* __cplusplus */

#define MEM_MEMORY_SIZE_TOO_SMALL                          (32)

/*
 * EXL, 15-Nov-2026:
 *
 * Функции для аллокации и освобождения памяти, поведение которых
 * настраивается на этапе компиляции.
 */
EP3_EXTERNAL void *MEM_Alloc(UINT32 size);
EP3_EXTERNAL void MEM_Free(void *address);

EP3_EXTERNAL void *MEM_Clone(const void *src_addr, SIZE_T size);
EP3_EXTERNAL void *MEM_Restore(void *dst_addr, void *src_addr, SIZE_T size);

#ifdef __cplusplus
}
#endif /* __cplusplus */

#endif /* !P2K_EP3_MEMORY_H */
