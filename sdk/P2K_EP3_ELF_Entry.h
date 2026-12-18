#ifndef P2K_EP3_ELF_ENTRY_H
#define P2K_EP3_ELF_ENTRY_H

#include "P2K_SDK_Base.h"

#include "P2K_EP3_Base.h"
#include "P2K_EP3_Args.h"

#ifdef __cplusplus
extern "C" {
#endif /* __cplusplus */

EP3_ENTRY_POINT EP3_STATUS_T EP3_ELF_Entry_MainRegister(EXEC_ARGS_T *args);

#if defined(FTR_HOST_BUILD)

EP3_INTERNAL EP3_STATUS_T ENT_Process_Auto_Run(const CFG_GEN_T *cfg);

#endif

#ifdef __cplusplus
}
#endif /* __cplusplus */

#endif /* !P2K_EP3_ELF_ENTRY_H */
