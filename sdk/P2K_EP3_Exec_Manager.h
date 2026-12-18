#ifndef P2K_EP3_EXEC_MANAGER_H
#define P2K_EP3_EXEC_MANAGER_H

#include "P2K_SDK_Base.h"

#include "P2K_EP3_Base.h"
#include "P2K_EP3_Args.h"

#ifdef __cplusplus
extern "C" {
#endif /* __cplusplus */

struct tagECM_LST_T {
	EXEC_ARGS_T *arr;
	UINT16 max;
	UINT16 cnt;
};

EP3_EXTERNAL EP3_STATUS_T ECM_Exec_Init(ECM_LST_T **ecm, UINT16 max);
EP3_EXTERNAL EP3_STATUS_T ECM_Exec_Find(EXEC_ARGS_T **exec, const WCHAR *fpath);
EP3_EXTERNAL EP3_STATUS_T ECM_Exec_Register(const EXEC_ARGS_T *exec);
EP3_EXTERNAL EP3_STATUS_T ECM_Exec_Unregister(const WCHAR *fpath);

EP3_PUBLIC_API BOOL EP3_API_ECM_Registered(const WCHAR *fpath);
EP3_PUBLIC_API ECM_LST_T *EP3_API_ECM_List(void);

#if defined(FTR_HOST_BUILD)

EP3_INTERNAL EP3_STATUS_T ECM_Find(EXEC_ARGS_T **exec, const WCHAR *fpath, const ECM_LST_T *ecm);
EP3_INTERNAL EP3_STATUS_T ECM_Register(ECM_LST_T *ecm, const EXEC_ARGS_T *exec);
EP3_INTERNAL EP3_STATUS_T ECM_Unregister(ECM_LST_T *ecm, const WCHAR *fpath);

#endif /* FTR_HOST_BUILD */

#ifdef __cplusplus
}
#endif /* __cplusplus */

#endif /* !P2K_EP3_EXEC_MANAGER_H */
