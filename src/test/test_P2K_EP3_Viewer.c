#include <P2K_SDK_Base.h>
#include <P2K_Application.h>
#include <P2K_UIS.h>

#include <P2K_EP3_Viewer.h>

#include <P2K_EP3_Test.h>

EP3_INTERNAL void test_Viewer_MainRegister(void) {
	Viewer_MainRegister();
}

EP3_INTERNAL void test_AppStart(void) {
	ASSERT_EQ_INT(SYN_SUCCESS, AppStart(NULL, 0x0000, NULL));
}

EP3_INTERNAL void test_AppExit(void) {
	ASSERT_EQ_INT(SYN_SUCCESS, AppExit(NULL, NULL));
}

EP3_INTERNAL void test_AppView(void) {
	APP_INSTANCE_DATA_T appd = { 0 };
	appd.dialog_hdl = UIS_NULL_HANDLE;

	ASSERT_EQ_INT(SYN_SUCCESS, AppView(NULL, &appd));
}

EP3_INTERNAL void test_EP3_API_Viewer(void) {
	ASSERT_EQ_INT(STATUS_APV_FAIL_ARGS_EMPTY, EP3_API_Viewer(NULL, NULL));
	ASSERT_EQ_INT(STATUS_APV_FAIL_ARGS_EMPTY, EP3_API_Viewer("", NULL));
	ASSERT_EQ_INT(STATUS_APV_FAIL_ARGS_EMPTY, EP3_API_Viewer(NULL, ""));
	ASSERT_EQ_INT(STATUS_APV_FAIL_ARGS_EMPTY, EP3_API_Viewer("", ""));

	ASSERT_EQ_INT(STATUS_APV_OK, EP3_API_Viewer("EP3 Title", "EP3 Message"));
	ASSERT_EQ_INT(STATUS_APV_OK, EP3_API_Viewer("EP3 Title", "EP3 Message %s", "New"));

	V("EP3 LOG Title", "EP3 LOG %s", "Message");
}

EP3_INTERNAL void test_EP3_API_Viewer_Unicode(void) {
	ASSERT_EQ_INT(STATUS_APV_FAIL_ARGS_EMPTY, EP3_API_Viewer_Unicode(NULL, NULL));
	ASSERT_EQ_INT(STATUS_APV_FAIL_ARGS_EMPTY, EP3_API_Viewer_Unicode(L"", NULL));
	ASSERT_EQ_INT(STATUS_APV_FAIL_ARGS_EMPTY, EP3_API_Viewer_Unicode(NULL, L""));
	ASSERT_EQ_INT(STATUS_APV_FAIL_ARGS_EMPTY, EP3_API_Viewer_Unicode(L"", L""));

	ASSERT_EQ_INT(STATUS_APV_OK, EP3_API_Viewer_Unicode(L"EP3 Title", L"EP3 Message"));

	VU(L"EP3 LOG Unicode Title", L"EP3 LOG Unicode Message");
}

EP3_INTERNAL void test_P2K_EP3_Viewer(void) {
	RUN_TEST(test_Viewer_MainRegister);

	RUN_TEST(test_AppStart);
	RUN_TEST(test_AppExit);
	RUN_TEST(test_AppView);

	RUN_TEST(test_EP3_API_Viewer);
	RUN_TEST(test_EP3_API_Viewer_Unicode);
}

int main(void) {
	test_P2K_EP3_Viewer();
	return RESULT_OK;
}
