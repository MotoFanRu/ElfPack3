#include <P2K_SDK_Base.h>
#include <P2K_SUAPI.h>

#include <P2K_Logger.h>

#include <P2K_EP3_Base.h>

EP3_EXTERNAL EP3_STATUS_T BSG_Base_Global_Register(const BASE_GLOBAL_T *bsg_base_global) {
	P();

	/*
	 * EXL, 15-Nov-2026:
	 *
	 * Регистрируем в SUAPI базовую структуру со всеми её полями, содержащими глобальные переменные и указатели.
	 */
	SU_RET_STATUS ret_status;
	suRegisterName(BASE_GLOBAL_STRUCT_NAME, (UINT32) ((ADDR) bsg_base_global), &ret_status);
	if (ret_status != SU_OK) {
		P();
		return STATUS_BSG_FAIL_REGISTER_STRUCT_NAME;
	}

	L("[EP3 BSG I]: %s\n", "Registered: " BASE_GLOBAL_STRUCT_NAME);
	L("[EP3 BSG I]:  bsg_base_global=" PRI_ADDR "\n", (ADDR) bsg_base_global);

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
	BASE_GLOBAL_T *bsg_base_global =
		(BASE_GLOBAL_T *) ((ADDR) suFindName(BASE_GLOBAL_STRUCT_NAME, SU_NOWAIT, &ret_status));
	if ((ret_status != SU_OK) || IS_NULL(bsg_base_global)) {
		P();
		return NULL;
	}

	D("[EP3 BSG D]: bsg_base_global=" PRI_ADDR "\n", (ADDR) bsg_base_global);
	return bsg_base_global;
}
