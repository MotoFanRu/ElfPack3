#ifndef P2K_EP3_ENV_VARS_H
#define P2K_EP3_ENV_VARS_H

#include "P2K_SDK_Base.h"

#include "P2K_EP3_Base.h"

#ifdef __cplusplus
extern "C" {
#endif /* __cplusplus */

#define ENV_VAR_ENTITY_MAX_LENGTH                          (128)

typedef struct tagENV_VAR_ENTITY_T {
	UINT32 hash;
	WCHAR var[ENV_VAR_ENTITY_MAX_LENGTH];
} ENV_VAR_ENTITY_T;

struct tagENV_VAR_T {
	UINT16 max;
	UINT16 cnt;
	ENV_VAR_ENTITY_T *vars;
};

EP3_EXTERNAL EP3_STATUS_T ENV_Vars_Init(ENV_VAR_T **env, UINT16 max);

EP3_PUBLIC_API EP3_STATUS_T EP3_ENV_setenv(const char *name, const WCHAR *env_var);
EP3_PUBLIC_API const WCHAR *EP3_ENV_getenv(const char *name);

#if defined(FTR_HOST_BUILD)

EP3_INTERNAL INT32 ENV_Vars_Get_Idx(const ENV_VAR_T *env, UINT32 hash);

EP3_INTERNAL EP3_STATUS_T ENV_Vars_setenv(ENV_VAR_T *env, const char *name, const WCHAR *env_var);
EP3_INTERNAL const WCHAR *ENV_Vars_getenv(const ENV_VAR_T *env, const char *name);

#endif /* FTR_HOST_BUILD */

#ifdef __cplusplus
}
#endif /* __cplusplus */

#endif /* !P2K_EP3_ENV_VARS_H */
