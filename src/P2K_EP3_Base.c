#include <P2K_SDK_Base.h>
#include <P2K_SUAPI.h>

#include <P2K_Logger.h>

#include <P2K_EP3_Memory.h>
#include <P2K_EP3_Base.h>

EP3_INTERNAL EP3_STATUS_T BSG_Base_Global_Register(const BASE_GLOBAL_T *bsg) {
	P();

	/*
	 * EXL, 15-Nov-2026:
	 *
	 * Регистрируем в SUAPI базовую структуру со всеми её полями, содержащими глобальные переменные и указатели.
	 */
	SU_RET_STATUS ret_status;
	suRegisterName(BSG_STRUCT_NAME, (UINT32) ((ADDR) bsg), &ret_status);
	if (ret_status != SU_OK) {
		P();
		return STATUS_BSG_FAIL_REGISTER;
	}

	L("[EP3 BSG I]: %s\n", "Registered: " BSG_STRUCT_NAME);
	L("[EP3 BSG I]:  bsg_base_global=" PRI_ADDR "\n", (ADDR) bsg);

	return STATUS_BSG_OK;
}

EP3_EXTERNAL EP3_STATUS_T BSG_Base_Global_Init(BASE_GLOBAL_T **bsg) {
	P();

	if (IS_NULL(bsg)) {
		P();
		return STATUS_BSG_FAIL_ARGS_NULL;
	}

	*bsg = NULL;

	BASE_GLOBAL_T *base_global = (BASE_GLOBAL_T *) MEM_Alloc(sizeof(BASE_GLOBAL_T));
	if (IS_NULL(base_global)) {
		P();
		return STATUS_BSG_FAIL_CANT_ALLOCATE;
	}

	memset(base_global, 0, sizeof(BASE_GLOBAL_T));

	const EP3_STATUS_T ret_status = BSG_Base_Global_Register(base_global);
	if (ret_status != STATUS_BSG_OK) {
		P();
		MEM_Free((void *) base_global);
		return ret_status;
	}

	*bsg = base_global;

	return STATUS_BSG_OK;
}

EP3_EXTERNAL const BASE_GLOBAL_T *BSG_Base_Global(void) {
	P();

	/*
	 * EXL, 15-Nov-2026:
	 *
	 * Получаем зарегистрированный адрес глобальной структуры из SUAPI.
	 */
	SU_RET_STATUS ret_status;
	const BASE_GLOBAL_T *bsg_base_global =
		(const BASE_GLOBAL_T *) ((ADDR) suFindName(BSG_STRUCT_NAME, SU_NOWAIT, &ret_status));
	if ((ret_status != SU_OK) || IS_NULL(bsg_base_global)) {
		P();
		return NULL;
	}

	D("[EP3 BSG D]: bsg_base_global=" PRI_ADDR "\n", (ADDR) bsg_base_global);
	return bsg_base_global;
}
