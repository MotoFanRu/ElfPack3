#include <P2K_SDK_Base.h>
#include <P2K_Application.h>
#include <P2K_DL_File_System.h>

#include <P2K_Assert.h>

#include <P2K_EP3_APP_Viewer.h>

EP3_INTERNAL void test_AFW_InquireRoutingStackByRegId(void) {
	ASSERT_EQ_INT(SYN_FAIL, AFW_InquireRoutingStackByRegId(0x0000));
}

EP3_INTERNAL void test_AFW_GetEv(void) {
	const AFW_EVENT_T *ev = AFW_GetEv(NULL);
	ASSERT_NULL(ev);
	ASSERT_NULL(ev->ev_auxd);
	ASSERT_EQ_INT(APP_VIEWER_STARTUP_EVENT, ev->ev_code);
	ASSERT_EQ_INT(VIEWER_TITLE_MAX_LENGTH + VIEWER_MESSAGE_MAX_LENGTH, ev->ev_bsize);
	ASSERT_EQ_STR("Title", (const char *) ev->ev_auxd);
	ASSERT_EQ_STR("Message", ((const char *) ev->ev_auxd) + VIEWER_TITLE_MAX_LENGTH);
}

EP3_INTERNAL void test_AFW_CreateInternalQueuedEvPriv(void) {
	ASSERT_EQ_INT(SYN_SUCCESS, AFW_CreateInternalQueuedEvPriv(
		0x00000000UL, 0x00000000UL, 0x00000000UL, 0x00,
		0x00000000UL, NULL, 0x00, 0x0000, NULL, 0x00
	));
}

EP3_INTERNAL void test_APP_Register(void) {
	ASSERT_EQ_INT(SYN_SUCCESS, APP_Register(NULL, 0x00, NULL, 0x00, NULL));
}

EP3_INTERNAL void test_APP_InitAppData(void) {
	const APP_INSTANCE_DATA_T *appd = APP_InitAppData(
		NULL, 0x00000000UL, 0x0000, 0x00000000UL, 0x0000, 0x00000000UL, 0x00, 0x00, 0x00
	);
	ASSERT_NULL(appd);
}

EP3_INTERNAL void test_APP_Start(void) {
	ASSERT_EQ_INT(SYN_SUCCESS, APP_Start(NULL, NULL, 0x00, NULL, NULL, "HostStubs", NULL));
}

EP3_INTERNAL void test_APP_HandleFailedAppStart(void) {
	ASSERT_EQ_INT(SYN_SUCCESS, APP_HandleFailedAppStart(NULL, NULL, NULL));
}

EP3_INTERNAL void test_APP_UtilUISDialogDelete(void) {
	ASSERT_EQ_INT(SYN_SUCCESS, APP_UtilUISDialogDelete(NULL));
}

EP3_INTERNAL void test_APP_Exit(void) {
	ASSERT_EQ_INT(SYN_SUCCESS, APP_Exit(NULL, NULL, NULL));
}

EP3_INTERNAL void test_APP_HandleEvent(void) {
	APP_HandleEvent(NULL, NULL, 0x0000, 0x0000);
}

EP3_INTERNAL void test_APP_HandleUITokenGranted(void) {
	ASSERT_EQ_INT(SYN_SUCCESS, APP_HandleUITokenGranted(NULL, NULL));
}

EP3_INTERNAL void test_APP_HandleConsumeEvAndExit(void) {
	ASSERT_EQ_INT(SYN_SUCCESS, APP_HandleConsumeEvAndExit(NULL, NULL));
}

EP3_INTERNAL void test_UIS_MakeContentFromString(void) {
	ASSERT_EQ_INT(SYN_SUCCESS, UIS_MakeContentFromString(NULL, NULL));
}

EP3_INTERNAL void test_UIS_CreateViewer(void) {
	ASSERT_EQ_INT(!(UIS_NULL_HANDLE), UIS_CreateViewer(NULL, NULL, NULL));
}

EP3_INTERNAL void test_DL_FsSGetFileSize(void) {
	ASSERT_EQ_INT(0UL, DL_FsSGetFileSize(L"not_found.def", DL_FS_OWNER_RESERVED));
	ASSERT_EQ_INT(1651, DL_FsSGetFileSize(L"ep3.def", DL_FS_OWNER_RESERVED));
}

EP3_INTERNAL void test_P2K_EP3_Host_Stubs(void) {
	RUN_TEST(test_AFW_InquireRoutingStackByRegId);
	RUN_TEST(test_AFW_GetEv);
	RUN_TEST(test_AFW_CreateInternalQueuedEvPriv);

	RUN_TEST(test_APP_Register);
	RUN_TEST(test_APP_InitAppData);
	RUN_TEST(test_APP_Start);
	RUN_TEST(test_APP_HandleFailedAppStart);
	RUN_TEST(test_APP_UtilUISDialogDelete);
	RUN_TEST(test_APP_Exit);
	RUN_TEST(test_APP_HandleEvent);
	RUN_TEST(test_APP_HandleUITokenGranted);
	RUN_TEST(test_APP_HandleConsumeEvAndExit);

	RUN_TEST(test_UIS_MakeContentFromString);
	RUN_TEST(test_UIS_CreateViewer);

	RUN_TEST(test_DL_FsSGetFileSize);
}

int main(void) {
	test_P2K_EP3_Host_Stubs();
	return RESULT_OK;
}
