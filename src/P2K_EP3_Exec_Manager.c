#include <P2K_SDK_Base.h>
#include <P2K_C_Lib.h>
#include <P2K_UIS_Ustring_Portable.h>

#include <P2K_Logger.h>

#include <P2K_EP3_Base.h>
#include <P2K_EP3_Args.h>
#include <P2K_EP3_Memory.h>
#include <P2K_EP3_File_System.h>
#include <P2K_EP3_Exec_Manager.h>

EP3_INTERNAL EP3_STATUS_T ECM_Find(EXEC_ARGS_T **exec, const WCHAR *fpath, const ECM_LST_T *ecm) {
	P();

	if (IS_NOT_NULL(exec)) {
		*exec = NULL;
	}
	if (IS_NULL(ecm)) {
		P();
		return STATUS_ECM_FAIL_ARGS_NULL;
	}
	if (IS_EMPTY_STR(fpath)) {
		P();
		return STATUS_ECM_FAIL_ARGS_EMPTY;
	}
	if (IS_ZERO(ecm->cnt)) {
		P();
		return STATUS_ECM_FAIL_NOT_FOUND;
	}
	if (IS_NULL(ecm->arr)) {
		P();
		return STATUS_ECM_FAIL_NOT_INITIALIZED;
	}

	for (UINT32 i = 0; i < ecm->cnt; i++) {
		const WCHAR *entry_fpath = ecm->arr[i].largs.fpath;
		if (IS_NON_EMPTY_STR(entry_fpath) && IS_ZERO(PORTABLE_u_strcmp(fpath, entry_fpath))) {
			DU("[EP3 ECM D]: Found: %s\n", fpath);
			if (IS_NOT_NULL(exec)) {
				*exec = &ecm->arr[i];
			}
			return STATUS_ECM_OK;
		}
	}

	DU("[EP3 ECM D]: Not found: %s\n", fpath);
	return STATUS_ECM_FAIL_NOT_FOUND;
}

EP3_INTERNAL EP3_STATUS_T ECM_Register(ECM_LST_T *ecm, const EXEC_ARGS_T *exec) {
	P();

	if (IS_NULL(ecm)) {
		P();
		return STATUS_ECM_FAIL_ARGS_NULL;
	}
	if (IS_NULL(exec)) {
		P();
		return STATUS_ECM_FAIL_ARGS_WRONG;
	}
	if (IS_EMPTY_STR(exec->largs.fpath)) {
		P();
		return STATUS_ECM_FAIL_ARGS_EMPTY;
	}
	if (IS_NULL(ecm->arr)) {
		P();
		return STATUS_ECM_FAIL_NOT_INITIALIZED;
	}

	EXEC_ARGS_T *existing = NULL;
	const EP3_STATUS_T find_status = ECM_Find(&existing, exec->largs.fpath, ecm);
	if (find_status == STATUS_ECM_OK) {
		LU("[EP3 ECM E]: Already registered: %s\n", exec->largs.fpath);
		return STATUS_ECM_FAIL_ALREADY_REGISTERED;
	}

	if (ecm->cnt >= ecm->max) {
		L("[EP3 ECM E]: ECM list full: %d\n", ecm->cnt);
		return STATUS_ECM_FAIL_FULL;
	}

	L("[EP3 ECM I]: Registered %02d:\n", ecm->cnt);
	LU("[EP3 ECM I]:  fpath=%s\n", exec->largs.fpath);

	ecm->arr[ecm->cnt] = *exec;
	ecm->cnt += 1;

	return STATUS_ECM_OK;
}

EP3_INTERNAL EP3_STATUS_T ECM_Unregister(ECM_LST_T *ecm, const WCHAR *fpath) {
	P();

	if (IS_NULL(ecm)) {
		P();
		return STATUS_ECM_FAIL_ARGS_NULL;
	}
	if (IS_EMPTY_STR(fpath)) {
		P();
		return STATUS_ECM_FAIL_ARGS_EMPTY;
	}
	if (IS_ZERO(ecm->cnt)) {
		P();
		return STATUS_ECM_FAIL_NOT_FOUND;
	}
	if (IS_NULL(ecm->arr)) {
		P();
		return STATUS_ECM_FAIL_NOT_INITIALIZED;
	}

	INT32 found_idx = -1;
	for (UINT32 i = 0; i < ecm->cnt; ++i) {
		const WCHAR *entry_fpath = ecm->arr[i].largs.fpath;
		if (IS_NON_EMPTY_STR(entry_fpath) && IS_ZERO(PORTABLE_u_strcmp(fpath, entry_fpath))) {
			found_idx = (INT32) i;
			break;
		}
	}

	if (found_idx < 0) {
		LU("[EP3 ECM E]: Not found: %s\n", fpath);
		return STATUS_ECM_FAIL_NOT_FOUND;
	}

	FS_Load_Free(&ecm->arr[found_idx].largs);

	for (UINT32 i = (UINT32) found_idx; i < (UINT32) ecm->cnt - 1; ++i) {
		ecm->arr[i] = ecm->arr[i + 1];
	}

	L("[EP3 ECM I]: Deregistered %02d:\n", found_idx);
	LU("[EP3 ECM I]:  fpath=%s\n", fpath);

	memset(&ecm->arr[ecm->cnt - 1], 0, sizeof(EXEC_ARGS_T));
	ecm->cnt -= 1;

	return STATUS_ECM_OK;
}

EP3_EXTERNAL EP3_STATUS_T ECM_Exec_Init(ECM_LST_T **ecm, const UINT16 max) {
	P();

	if (IS_NULL(ecm)) {
		P();
		return STATUS_ECM_FAIL_ARGS_NULL;
	}

	*ecm = NULL;

	if (IS_ZERO(max)) {
		P();
		return STATUS_ECM_FAIL_ARGS_WRONG;
	}

	ECM_LST_T *ecm_exec = (ECM_LST_T *) MEM_Alloc(sizeof(ECM_LST_T));
	if (IS_NULL(ecm_exec)) {
		P();
		return STATUS_ECM_FAIL_CANT_ALLOCATE;
	}

	memset(ecm_exec, 0, sizeof(ECM_LST_T));

	ecm_exec->cnt = 0;
	ecm_exec->max = max;
	ecm_exec->arr = (EXEC_ARGS_T *) MEM_Alloc(sizeof(EXEC_ARGS_T) * ecm_exec->max);
	if (IS_NULL(ecm_exec->arr)) {
		P();
		MEM_Free((void *) ecm_exec);
		return STATUS_ECM_FAIL_CANT_ALLOCATE;
	}

	memset(ecm_exec->arr, 0, sizeof(EXEC_ARGS_T) * ecm_exec->max);

	*ecm = ecm_exec;

	return STATUS_ECM_OK;
}

EP3_EXTERNAL EP3_STATUS_T ECM_Exec_Find(EXEC_ARGS_T **exec, const WCHAR *fpath) {
	P();

	const ECM_LST_T *ecm = EP3_API_ECM_List();
	if (IS_NULL(ecm)) {
		P();
		return STATUS_ECM_FAIL;
	}

	return ECM_Find(exec, fpath, ecm);
}

EP3_EXTERNAL EP3_STATUS_T ECM_Exec_Register(const EXEC_ARGS_T *exec) {
	P();

	ECM_LST_T *ecm = EP3_API_ECM_List();
	if (IS_NULL(ecm)) {
		P();
		return STATUS_ECM_FAIL;
	}

	return ECM_Register(ecm, exec);
}

EP3_EXTERNAL EP3_STATUS_T ECM_Exec_Unregister(const WCHAR *fpath) {
	P();

	ECM_LST_T *ecm = EP3_API_ECM_List();
	if (IS_NULL(ecm)) {
		P();
		return STATUS_ECM_FAIL;
	}

	return ECM_Unregister(ecm, fpath);
}

EP3_PUBLIC_API BOOL EP3_API_ECM_Registered(const WCHAR *fpath) {
	P();

	const ECM_LST_T *ecm = EP3_API_ECM_List();
	if (IS_NULL(ecm)) {
		P();
		return FALSE;
	}
	EXEC_ARGS_T *exec = NULL;
	const EP3_STATUS_T ret_status = ECM_Find(&exec, fpath, ecm);
	if (ret_status != STATUS_ECM_OK) {
		P();
		return FALSE;
	}
	return TRUE;
}

EP3_PUBLIC_API ECM_LST_T *EP3_API_ECM_List(void) {
	P();

	const BASE_GLOBAL_T *bsg = BSG_Base_Global();
	if (IS_NULL(bsg)) {
		P();
		return NULL;
	}

	return bsg->ecm;
}
