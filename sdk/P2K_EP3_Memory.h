#ifndef P2K_EP3_MEMORY_H
#define P2K_EP3_MEMORY_H

#include "P2K_SDK_Base.h"

#include "P2K_EP3_Base.h"

#ifdef __cplusplus
extern "C" {
#endif /* __cplusplus */

/*
 * EXL, 15-Nov-2026:
 *
 * Функции для аллокации и освобождения памяти, поведение которых
 * настраивается на этапе компиляции.
 */
EP3_EXTERNAL void *MEM_Alloc(UINT32 size);
EP3_EXTERNAL void MEM_Free(void *address);

#ifdef __cplusplus
}
#endif /* __cplusplus */

#endif /* !P2K_EP3_MEMORY_H */
