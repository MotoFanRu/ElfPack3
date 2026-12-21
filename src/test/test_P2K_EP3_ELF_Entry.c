#include <P2K_SDK_Base.h>

#include <P2K_EP3_Test.h>

#include <P2K_EP3_Base.h>
#include <P2K_EP3_CFG_Config.h>
#include <P2K_EP3_Events.h>
#include <P2K_EP3_ELF_Entry.h>

EP3_INTERNAL void test_ENT_Process_Auto_Run(void) {
	CFG_GEN_T cfg = { 0 };

	ASSERT_EQ_INT(STATUS_ENT_FAIL_ARGS_NULL, ENT_Process_Auto_Run(NULL));

	ASSERT_EQ_INT(0, cfg.autorun_cnt);
	ASSERT_EQ_INT(0, cfg.autorun_max);
	ASSERT_EQ_INT(STATUS_ENT_OK, ENT_Process_Auto_Run(&cfg));
	ASSERT_EQ_INT(0, cfg.autorun_cnt);
	ASSERT_EQ_INT(0, cfg.autorun_max);

	ASSERT_NOT_NULL(BSG_Base_Global_Host(FALSE));

	cfg.autorun_cnt = 1;
	cfg.autorun_max = 10;
	cfg.autorun = (CFG_AUTO_RUN_T *) malloc(sizeof(CFG_AUTO_RUN_T) * cfg.autorun_max);
	cfg.autorun[0].event = EP3_EV_BASE;
	memcpy(cfg.autorun[0].path, L"elf_ale/hello.elf", sizeof(WCHAR) * 18);
	memcpy(cfg.autorun[0].args, L"/a/elf/hello.dat", sizeof(WCHAR) * 17);
	ASSERT_EQ_INT(STATUS_ENT_OK, ENT_Process_Auto_Run(&cfg));

	ASSERT_NULL(BSG_Base_Global_Host(TRUE));
}

EP3_INTERNAL void test_EP3_ELF_Entry_MainRegister(void) {
	/*
	 * EXL, 15-Nov-2026:
	 *
	 * Нет смысла освобождать память после инициализации всех структур ELF-лоадера.
	 * На телефоне он никогда не переинициализиуется во время его работы.
	 * Единственное, что интересно, это сосчитать количество выделенной памяти во
	 * всех инициализирующих функциях.
	 */
	ASSERT_EQ_INT(STATUS_FST_FAIL_FILE_TOO_SMALL_OR_NOT_EXIST, EP3_ELF_Entry_MainRegister(NULL));
}

EP3_INTERNAL void test_P2K_EP3_ELF_Entry(void) {
	RUN_TEST(test_ENT_Process_Auto_Run);

	// RUN_TEST(test_EP3_ELF_Entry_MainRegister);
}

int main(void) {
	test_P2K_EP3_ELF_Entry();
	return RESULT_OK;
}
