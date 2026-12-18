#include <P2K_SDK_Base.h>
#include <P2K_Application.h>
#include <P2K_UIS_Ustring_Portable.h>

#include <P2K_EP3_Test.h>

#include <P2K_EP3_Base.h>
#include <P2K_EP3_Args.h>
#include <P2K_EP3_Exec_Manager.h>

EP3_INTERNAL void test_ECM_Find(void) {
	EXEC_ARGS_T *exec;
	ECM_LST_T ecm = { 0 };
	char path[BSG_MAX_FILE_PATH_LENGTH];

	ASSERT_EQ_INT(STATUS_ECM_FAIL_ARGS_NULL, ECM_Find(NULL, NULL, NULL));
	ASSERT_EQ_INT(STATUS_ECM_FAIL_ARGS_EMPTY, ECM_Find(NULL, NULL, &ecm));
	ASSERT_EQ_INT(STATUS_ECM_FAIL_ARGS_EMPTY, ECM_Find(NULL, L"", &ecm));

	ASSERT_EQ_INT(STATUS_ECM_FAIL_NOT_FOUND, ECM_Find(&exec, L"ep3.elf", &ecm));
	ASSERT_NULL(exec);

	ecm.cnt = 1;
	ecm.max = 1;
	ASSERT_EQ_INT(STATUS_ECM_FAIL_NOT_INITIALIZED, ECM_Find(&exec, L"ep3.elf", &ecm));
	ASSERT_NULL(exec);

	ecm.arr = malloc(sizeof(EXEC_ARGS_T) * ecm.max);
	memcpy(ecm.arr[0].largs.fpath, L"ep3.elf", sizeof(WCHAR) * 8);
	ASSERT_EQ_INT(STATUS_ECM_OK, ECM_Find(&exec, L"ep3.elf", &ecm));
	ASSERT_NOT_NULL(exec);
	PORTABLE_u_utoa(ecm.arr[0].largs.fpath, path);
	ASSERT_EQ_STR("ep3.elf", path);
	free(ecm.arr);

	ecm.cnt = 3;
	ecm.max = 5;
	ecm.arr = malloc(sizeof(EXEC_ARGS_T) * ecm.max);
	memcpy(ecm.arr[0].largs.fpath, L"ep3.elf", sizeof(WCHAR) * 8);
	memcpy(ecm.arr[1].largs.fpath, L"ep2.elf", sizeof(WCHAR) * 8);
	memcpy(ecm.arr[2].largs.fpath, L"ep1.elf", sizeof(WCHAR) * 8);

	ASSERT_EQ_INT(STATUS_ECM_OK, ECM_Find(&exec, L"ep1.elf", &ecm));
	ASSERT_NOT_NULL(exec);
	PORTABLE_u_utoa(ecm.arr[2].largs.fpath, path);
	ASSERT_EQ_STR("ep1.elf", path);

	ASSERT_EQ_INT(STATUS_ECM_OK, ECM_Find(&exec, L"ep2.elf", &ecm));
	ASSERT_NOT_NULL(exec);
	PORTABLE_u_utoa(ecm.arr[1].largs.fpath, path);
	ASSERT_EQ_STR("ep2.elf", path);

	ASSERT_EQ_INT(STATUS_ECM_OK, ECM_Find(&exec, L"ep3.elf", &ecm));
	ASSERT_NOT_NULL(exec);
	PORTABLE_u_utoa(ecm.arr[0].largs.fpath, path);
	ASSERT_EQ_STR("ep3.elf", path);

	ASSERT_EQ_INT(STATUS_ECM_FAIL_NOT_FOUND, ECM_Find(&exec, L"ep4.elf", &ecm));
	ASSERT_NULL(exec);

	free(ecm.arr);
}

EP3_INTERNAL void test_ECM_Register(void) {
	ECM_LST_T ecm = { 0 };
	EXEC_ARGS_T exec = { 0 };

	ASSERT_EQ_INT(STATUS_ECM_FAIL_ARGS_NULL, ECM_Register(NULL, NULL));
	ASSERT_EQ_INT(STATUS_ECM_FAIL_ARGS_WRONG, ECM_Register(&ecm, NULL));
	ASSERT_EQ_INT(STATUS_ECM_FAIL_ARGS_EMPTY, ECM_Register(&ecm, &exec));

	memcpy(exec.largs.fpath, L"", sizeof(WCHAR) * 1);
	ASSERT_EQ_INT(STATUS_ECM_FAIL_ARGS_EMPTY, ECM_Register(&ecm, &exec));

	memcpy(exec.largs.fpath, L"ep1.elf", sizeof(WCHAR) * 8);
	ASSERT_EQ_INT(STATUS_ECM_FAIL_NOT_INITIALIZED, ECM_Register(&ecm, &exec));

	ecm.max = 3;
	ecm.arr = malloc(sizeof(EXEC_ARGS_T) * ecm.max);
	ASSERT_EQ_INT(0, ecm.cnt);

	memcpy(exec.largs.fpath, L"ep1.elf", sizeof(WCHAR) * 8);
	ASSERT_EQ_INT(STATUS_ECM_OK, ECM_Register(&ecm, &exec));
	ASSERT_EQ_INT(1, ecm.cnt);

	memcpy(exec.largs.fpath, L"ep1.elf", sizeof(WCHAR) * 8);
	ASSERT_EQ_INT(STATUS_ECM_FAIL_ALREADY_REGISTERED, ECM_Register(&ecm, &exec));
	ASSERT_EQ_INT(1, ecm.cnt);

	memcpy(exec.largs.fpath, L"ep2.elf", sizeof(WCHAR) * 8);
	ASSERT_EQ_INT(STATUS_ECM_OK, ECM_Register(&ecm, &exec));
	ASSERT_EQ_INT(2, ecm.cnt);
	
	memcpy(exec.largs.fpath, L"ep3.elf", sizeof(WCHAR) * 8);
	ASSERT_EQ_INT(STATUS_ECM_OK, ECM_Register(&ecm, &exec));
	ASSERT_EQ_INT(3, ecm.cnt);

	memcpy(exec.largs.fpath, L"ep4.elf", sizeof(WCHAR) * 8);
	ASSERT_EQ_INT(STATUS_ECM_FAIL_FULL, ECM_Register(&ecm, &exec));
	ASSERT_EQ_INT(3, ecm.cnt);

	free(ecm.arr);
}

EP3_INTERNAL void test_ECM_Unregister(void) {
	ECM_LST_T ecm = { 0 };
	EXEC_ARGS_T exec = { 0 };
	char path[BSG_MAX_FILE_PATH_LENGTH];

	ASSERT_EQ_INT(STATUS_ECM_FAIL_ARGS_NULL, ECM_Unregister(NULL, NULL));
	ASSERT_EQ_INT(STATUS_ECM_FAIL_ARGS_EMPTY, ECM_Unregister(&ecm, NULL));
	ASSERT_EQ_INT(STATUS_ECM_FAIL_ARGS_EMPTY, ECM_Unregister(&ecm, L""));

	ASSERT_EQ_INT(STATUS_ECM_FAIL_NOT_FOUND, ECM_Unregister(&ecm, L"ep3.elf"));

	ecm.cnt = 1;
	ecm.max = 3;
	ASSERT_EQ_INT(STATUS_ECM_FAIL_NOT_INITIALIZED, ECM_Unregister(&ecm, L"ep3.elf"));

	ecm.cnt = 0;
	ecm.arr = malloc(sizeof(EXEC_ARGS_T) * ecm.max);

	memcpy(exec.largs.fpath, L"ep1.elf", sizeof(WCHAR) * 8);
	ASSERT_EQ_INT(STATUS_ECM_OK, ECM_Register(&ecm, &exec));
	ASSERT_EQ_INT(1, ecm.cnt);

	memcpy(exec.largs.fpath, L"ep2.elf", sizeof(WCHAR) * 8);
	ASSERT_EQ_INT(STATUS_ECM_OK, ECM_Register(&ecm, &exec));
	ASSERT_EQ_INT(2, ecm.cnt);

	memcpy(exec.largs.fpath, L"ep3.elf", sizeof(WCHAR) * 8);
	ASSERT_EQ_INT(STATUS_ECM_OK, ECM_Register(&ecm, &exec));
	ASSERT_EQ_INT(3, ecm.cnt);

	ASSERT_EQ_INT(STATUS_ECM_FAIL_NOT_FOUND, ECM_Unregister(&ecm, L"ep4.elf"));
	ASSERT_EQ_INT(3, ecm.cnt);

	ASSERT_EQ_INT(STATUS_ECM_OK, ECM_Unregister(&ecm, L"ep2.elf"));
	ASSERT_EQ_INT(2, ecm.cnt);
	PORTABLE_u_utoa(ecm.arr[0].largs.fpath, path);
	ASSERT_EQ_STR("ep1.elf", path);
	PORTABLE_u_utoa(ecm.arr[1].largs.fpath, path);
	ASSERT_EQ_STR("ep3.elf", path);
	PORTABLE_u_utoa(ecm.arr[2].largs.fpath, path);
	ASSERT_EQ_STR("", path);

	ASSERT_EQ_INT(STATUS_ECM_OK, ECM_Unregister(&ecm, L"ep1.elf"));
	ASSERT_EQ_INT(1, ecm.cnt);
	PORTABLE_u_utoa(ecm.arr[0].largs.fpath, path);
	ASSERT_EQ_STR("ep3.elf", path);
	PORTABLE_u_utoa(ecm.arr[1].largs.fpath, path);
	ASSERT_EQ_STR("", path);
	PORTABLE_u_utoa(ecm.arr[2].largs.fpath, path);
	ASSERT_EQ_STR("", path);

	ASSERT_EQ_INT(STATUS_ECM_OK, ECM_Unregister(&ecm, L"ep3.elf"));
	ASSERT_EQ_INT(0, ecm.cnt);
	PORTABLE_u_utoa(ecm.arr[0].largs.fpath, path);
	ASSERT_EQ_STR("", path);
	PORTABLE_u_utoa(ecm.arr[1].largs.fpath, path);
	ASSERT_EQ_STR("", path);
	PORTABLE_u_utoa(ecm.arr[2].largs.fpath, path);
	ASSERT_EQ_STR("", path);

	free(ecm.arr);
}

EP3_INTERNAL void test_ECM_Exec_Init(void) {
	ECM_LST_T *ecm = NULL;
	ASSERT_NULL(ecm);

	ASSERT_EQ_INT(STATUS_ECM_FAIL_ARGS_NULL, ECM_Exec_Init(NULL, 0));
	ASSERT_NULL(ecm);

	ASSERT_EQ_INT(STATUS_ECM_FAIL_ARGS_WRONG, ECM_Exec_Init(&ecm, 0));
	ASSERT_NULL(ecm);

	ASSERT_EQ_INT(STATUS_ECM_OK, ECM_Exec_Init(&ecm, 16));
	ASSERT_NOT_NULL(ecm);
	ASSERT_EQ_INT(16, ecm->max);
	ASSERT_NOT_NULL(ecm->arr);

	free(ecm->arr);
	free(ecm);
}

EP3_INTERNAL void test_ECM_Exec_Find(void) {
	EXEC_ARGS_T *exec = NULL;
	ASSERT_EQ_INT(STATUS_ECM_FAIL, ECM_Exec_Find(&exec, L"ep3.elf"));
	ASSERT_NULL(exec);
}

EP3_INTERNAL void test_ECM_Exec_Register(void) {
	const EXEC_ARGS_T exec = { 0 };
	ASSERT_EQ_INT(STATUS_ECM_FAIL, ECM_Exec_Register(&exec));
}

EP3_INTERNAL void test_ECM_Exec_Unregister(void) {
	ASSERT_EQ_INT(STATUS_ECM_FAIL, ECM_Exec_Unregister(L"ep3.elf"));
}

EP3_INTERNAL void test_EP3_API_ECM_Registered(void) {
	ASSERT_FALSE(EP3_API_ECM_Registered(L"ep3.elf"));
}

EP3_INTERNAL void test_EP3_API_ECM_List(void) {
	ASSERT_NULL(EP3_API_ECM_List());
}

EP3_INTERNAL void test_P2K_EP3_Exec_Manager(void) {
	RUN_TEST(test_ECM_Find);
	RUN_TEST(test_ECM_Register);
	RUN_TEST(test_ECM_Unregister);

	RUN_TEST(test_ECM_Exec_Init);
	RUN_TEST(test_ECM_Exec_Find);
	RUN_TEST(test_ECM_Exec_Register);
	RUN_TEST(test_ECM_Exec_Unregister);

	RUN_TEST(test_EP3_API_ECM_Registered);
	RUN_TEST(test_EP3_API_ECM_List);
}

int main(void) {
	test_P2K_EP3_Exec_Manager();
	return RESULT_OK;
}
