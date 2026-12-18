#ifndef P2K_EP3_BIN_LOADER_H
#define P2K_EP3_BIN_LOADER_H

#include "P2K_SDK_Base.h"

#include "P2K_EP3_Base.h"
#include "P2K_EP3_Exec_Manager.h"

#ifdef __cplusplus
extern "C" {
#endif /* __cplusplus */

/*
 * EXL, 15-Nov-2026:
 *
 * Функция точки входа бинарного образа, при возвращении результата
 * исполнения `STATUS_EXE_FREE_MEMORY` автоматически освобождает память и
 * восстанавливает клонированные блоки.
 */
typedef EP3_STATUS_T (* EP3_BIN_LOADER_FUNC_T)(EXEC_ARGS_T *args);

/*
 * EXL, 15-Nov-2026:
 *
 * Функции загрузки бинарного образа в память и переход к его исполнению.
 */
EP3_PUBLIC_API EP3_STATUS_T EP3_API_BIN_Jump(LOAD_ARGS_T *args);
EP3_PUBLIC_API EP3_STATUS_T EP3_API_BIN_Load(LOAD_ARGS_T *args);
EP3_PUBLIC_API EP3_STATUS_T EP3_API_BIN_Free(LOAD_ARGS_T *args);

#if defined(FTR_HOST_BUILD)

EP3_INTERNAL EP3_STATUS_T BIN_LDR_Jump_To(EXEC_ARGS_T *args);

#endif /* FTR_HOST_BUILD */

#ifdef __cplusplus
}
#endif /* __cplusplus */

#endif /* !P2K_EP3_BIN_LOADER_H */
