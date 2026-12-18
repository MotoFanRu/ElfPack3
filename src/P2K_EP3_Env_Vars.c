#include <P2K_SDK_Base.h>
#include <P2K_Hash_Portable.h>
#include <P2K_UIS_Ustring_Portable.h>

#include <P2K_Logger.h>

#include <P2K_EP3_Base.h>
#include <P2K_EP3_Memory.h>
#include <P2K_EP3_Env_Vars.h>

EP3_EXTERNAL EP3_STATUS_T ENV_Vars_Init(ENV_VAR_T **env_var, const UINT16 max) {
	P();

	if (IS_NULL(env_var)) {
		P();
		return STATUS_ENV_FAIL_ARGS_NULL;
	}

	if (IS_ZERO(max)) {
		*env_var = NULL;
		L("[EP3 ENV W]: %s\n", "Env Vars disabled.");
		return STATUS_ENV_OK;
	}

	ENV_VAR_T *env = (ENV_VAR_T *) MEM_Alloc(sizeof(ENV_VAR_T));
	if (IS_NULL(env)) {
		P();
		return STATUS_ENV_FAIL_CANT_ALLOCATE;
	}

	memset(env, 0, sizeof(ENV_VAR_T));

	env->cnt = 0;
	env->max = max;
	env->vars = (ENV_VAR_ENTITY_T *) MEM_Alloc(sizeof(ENV_VAR_ENTITY_T) * env->max);
	if (IS_NULL(env->vars)) {
		L("[EP3 ENV E]: Cannot alloc: %d\n", (UINT32) (sizeof(ENV_VAR_ENTITY_T) * env->max));
		MEM_Free((void *) env);
		return STATUS_ENV_FAIL_CANT_ALLOCATE;
	}

	memset(env->vars, 0, sizeof(ENV_VAR_ENTITY_T) * env->max);

	*env_var = env;

	L("[EP3 ENV I]: Env Vars enabled, max: %d\n", max);

	return STATUS_ENV_OK;
}

EP3_INTERNAL INT32 ENV_Vars_Get_Idx(const ENV_VAR_T *env, const UINT32 hash) {
	int low = 0;
	int high = (int) env->cnt - 1;

	while (low <= high) {
		const int mid = low + (high - low) / 2;

		if (env->vars[mid].hash == hash) {
			return mid;
		}

		if (env->vars[mid].hash < hash) {
			low = mid + 1;
		} else {
			high = mid - 1;
		}
	}

	return -1;
}

EP3_INTERNAL EP3_STATUS_T ENV_Vars_setenv(ENV_VAR_T *env, const char *name, const WCHAR *env_var) {
	P();

	if (IS_EMPTY_STR(name)) {
		P();
		return STATUS_ENV_FAIL_ARGS_EMPTY;
	}

	const UINT32 hash = FNV1A32(name);
	const int idx = ENV_Vars_Get_Idx(env, hash);

	if (IS_NULL(env_var)) {
		if (idx < 0) {
			L("[EP3 ENV E]: Not found: 0x%08X %s\n", hash, name);
			return STATUS_ENV_FAIL_NOT_FOUND;
		}

		const ENV_VAR_ENTITY_T deleted = env->vars[idx];

		for (UINT32 i = (UINT32) idx; i < (UINT32) env->cnt - 1; ++i) {
			env->vars[i] = env->vars[i + 1];
		}

		env->vars[env->cnt - 1].hash = 0x00000000UL;
		memset(env->vars[env->cnt - 1].var, 0, ENV_VAR_ENTITY_MAX_LENGTH * sizeof(WCHAR));

		env->cnt -= 1;

		L("[EP3 ENV I]: Deleted %d: 0x%08X %s\n", idx, deleted.hash, name);

		return STATUS_ENV_OK;
	}

	INT32 env_var_len = PORTABLE_u_strlen(env_var);
	if (env_var_len >= ENV_VAR_ENTITY_MAX_LENGTH) {
		env_var_len = ENV_VAR_ENTITY_MAX_LENGTH - 1;
	}

	if (idx >= 0) {
		memset(env->vars[idx].var, 0, ENV_VAR_ENTITY_MAX_LENGTH * sizeof(WCHAR));
		memcpy(env->vars[idx].var, env_var, (UINT32) env_var_len * sizeof(WCHAR));
		env->vars[idx].var[env_var_len] = UNICODE_NULL;
		L("[EP3 ENV W]: Replaced %d: 0x%08X %s\n", idx, hash, name);
		return STATUS_ENV_OK;
	}

	if (env->cnt >= env->max) {
		L("[EP3 ENV E]: Env Vars full: %d\n", env->cnt);
		return STATUS_ENV_FAIL_FULL;
	}

	UINT32 pos = 0;
	while ((pos < env->cnt) && (env->vars[pos].hash < hash)) {
		++pos;
	}

	for (UINT32 i = env->cnt; i > pos; --i) {
		env->vars[i] = env->vars[i - 1];
	}

	env->vars[pos].hash = hash;
	memset(env->vars[pos].var, 0, ENV_VAR_ENTITY_MAX_LENGTH * sizeof(WCHAR));
	memcpy(env->vars[pos].var, env_var, (UINT32) env_var_len * sizeof(WCHAR));
	env->vars[pos].var[env_var_len] = UNICODE_NULL;

	env->cnt += 1;

	L("[EP3 ENV I]: Inserted %d: 0x%08X %s\n", pos, env->vars[pos].hash, name);

	return STATUS_ENV_OK;
}

EP3_INTERNAL const WCHAR *ENV_Vars_getenv(const ENV_VAR_T *env, const char *name) {
	P();

	if (IS_EMPTY_STR(name)) {
		P();
		return NULL;
	}

	const UINT32 hash = FNV1A32(name);
	const int idx = ENV_Vars_Get_Idx(env, hash);
	if (idx < 0) {
		L("[EP3 ENV E]: Not found: 0x%08X %s\n", hash, name);
		return NULL;
	}

	L("[EP3 ENV I]: Found %d: 0x%08X %s\n", idx, env->vars[idx].hash, name);

	return env->vars[idx].var;
}

EP3_PUBLIC_API EP3_STATUS_T EP3_ENV_setenv(const char *name, const WCHAR *env_var) {
	const BASE_GLOBAL_T *bsg = BSG_Base_Global();
	if (IS_NULL(bsg) || IS_NULL(bsg->env) || IS_NULL(bsg->env->vars)) {
		P();
		return STATUS_ENV_FAIL;
	}
	return ENV_Vars_setenv(bsg->env, name, env_var);
}

EP3_PUBLIC_API const WCHAR *EP3_ENV_getenv(const char *name) {
	const BASE_GLOBAL_T *bsg = BSG_Base_Global();
	if (IS_NULL(bsg) || IS_NULL(bsg->env) || IS_NULL(bsg->env->vars)) {
		P();
		return NULL;
	}
	return ENV_Vars_getenv(bsg->env, name);
}
