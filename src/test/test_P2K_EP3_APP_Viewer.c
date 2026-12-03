#include <P2K_SDK_Base.h>
#include <P2K_Application.h>
#include <P2K_UIS.h>

#include <P2K_Assert.h>

#include <P2K_EP3_APP_Viewer.h>

EP3_INTERNAL void test_APP_Viewer_MainRegister(void) {
	APP_Viewer_MainRegister();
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

EP3_INTERNAL void test_EP3_API_View(void) {
	ASSERT_EQ_INT(STATUS_APV_FAIL_ARGS_EMPTY, EP3_API_View(NULL, NULL));
	ASSERT_EQ_INT(STATUS_APV_FAIL_ARGS_EMPTY, EP3_API_View("", NULL));
	ASSERT_EQ_INT(STATUS_APV_FAIL_ARGS_EMPTY, EP3_API_View(NULL, ""));
	ASSERT_EQ_INT(STATUS_APV_FAIL_ARGS_EMPTY, EP3_API_View("", ""));

	ASSERT_EQ_INT(STATUS_APV_OK, EP3_API_View("EP3 Title", "EP3 Message"));
	ASSERT_EQ_INT(STATUS_APV_OK, EP3_API_View("EP3 Title", "EP3 Message %s", "New"));

	V("EP3 LOG Title", "EP3 LOG %s", "Message");
}

EP3_INTERNAL void test_P2K_EP3_APP_Viewer(void) {
	RUN_TEST(test_APP_Viewer_MainRegister);

	RUN_TEST(test_AppStart);
	RUN_TEST(test_AppExit);
	RUN_TEST(test_AppView);

	RUN_TEST(test_EP3_API_View);
}

int main(void) {
	test_P2K_EP3_APP_Viewer();
	return RESULT_OK;
}
