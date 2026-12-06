#include <P2K_SDK_Base.h>
#include <P2K_SUAPI.h>

#include <P2K_Logger.h>

#include <P2K_EP3_Base.h>

EP3_EXTERNAL EP3_STATUS_T EP3_Base_Global_Register(const EP3_BASE_GLOBAL_T *ep3_base) {
	/*
	 * EXL, 15-Nov-2026:
	 *
	 * Регистрируем в SUAPI базовую структуру со всеми её полями,
	 * содержащими глобальные переменные и указатели.
	 */
	SU_RET_STATUS ret_status;
	suRegisterName(EP3_BASE_GLOBAL, (UINT32) ((ADDR) ep3_base), &ret_status);
	if (ret_status != SU_OK) {
		P();
		D("[E3 BS E]: %s\n", "suRegisterName()");
		D("[E3 BS E]:  ret_status=0x%08X\n", ret_status);
		return STATUS_BASE_FAIL_REGISTER;
	}

	L("[E3 BS I]: %s\n", "Registered: " EP3_BASE_GLOBAL);
	L("[E3 BS I]:  ep3_base=" PRI_ADDR "\n", (ADDR) ep3_base);

	return STATUS_BASE_OK;
}

EP3_EXTERNAL const EP3_BASE_GLOBAL_T *EP3_Base_Global(void) {
	/*
	 * EXL, 15-Nov-2026:
	 *
	 * Получаем зарегистрированный адрес глобальной структуры из SUAPI.
	 */
	SU_RET_STATUS ret_status;
	EP3_BASE_GLOBAL_T *ep3_base =
		(EP3_BASE_GLOBAL_T *) ((ADDR) suFindName(EP3_BASE_GLOBAL, SU_NOWAIT, &ret_status));
	if ((ret_status != SU_OK) || IS_NULL(ep3_base)) {
		P();
		return NULL;
	}

	D("[E3 DF D]: ep3_base=" PRI_ADDR "\n", (ADDR) ep3_base);
	return ep3_base;
}
