#include <P2K_SDK_Base.h>
#include <P2K_SUAPI.h>
#include <P2K_DL_File_System.h>
#include <P2K_Application.h>

#include <P2K_EP3_Test.h>

#include <P2K_EP3_Base.h>
#include <P2K_EP3_BIN_Entry.h>
#include <P2K_EP3_Task_Reactor.h>
#include <P2K_EP3_Viewer.h>

EP3_INTERNAL void test_BSG_Base_Global_Host(void) {
	ASSERT_NOT_NULL(BSG_Base_Global_Host(FALSE));
	ASSERT_NULL(BSG_Base_Global_Host(TRUE));
}

EP3_INTERNAL void test_suAllocMem(void) {
	SU_RET_STATUS ret;
	ASSERT_NOT_NULL(suAllocMem(1024 * 1024, &ret));
	ASSERT_EQ_INT(SU_OK, ret);
}

EP3_INTERNAL void test_suFreeMem(void) {
	SU_RET_STATUS ret;
	void *mem = suAllocMem(1024 * 1024, &ret);
	ASSERT_NOT_NULL(mem);
	ASSERT_EQ_INT(SU_OK, ret);

	suFreeMem(mem);
}

EP3_INTERNAL void test_suCreateQueue(void) {
	SU_RET_STATUS ret;

	ASSERT_NOT_NULL(suCreateQueue(&ret));
	ASSERT_EQ_INT(SU_OK, ret);
}

EP3_INTERNAL void test_suCreatePortFromQueue(void) {
	SU_RET_STATUS ret;

	SU_QUEUE_HANDLE queue_handle = suCreateQueue(&ret);
	ASSERT_NOT_NULL(suCreatePortFromQueue(queue_handle, 0xFEED, &ret));
	ASSERT_EQ_INT(SU_OK, ret);
}

EP3_INTERNAL void test_suRegisterName(void) {
	SU_RET_STATUS ret;

	suRegisterName("ep3/name", (UINT32) ((ADDR) 0x10000000UL), &ret);
	ASSERT_EQ_INT(SU_OK, ret);
}

EP3_INTERNAL void test_suFindName(void) {
	SU_RET_STATUS ret;

	const UINT32 status = suFindName(BSG_STRUCT_NAME, SU_NOWAIT, &ret);
	ASSERT_EQ_INT(0x00000000UL, status);
	ASSERT_EQ_INT(SU_OK, ret);
}

EP3_INTERNAL void test_suCreateMessage(void) {
	SU_RET_STATUS ret;

	SU_QUEUE_HANDLE queue_handle = suCreateQueue(&ret);
	SU_PORT_HANDLE port_handle = suCreatePortFromQueue(queue_handle, 0xFEED, &ret);

	ASSERT_NOT_NULL(suCreateMessage(1024 * 1024, 0, port_handle, &ret));
	ASSERT_EQ_INT(SU_OK, ret);
}

EP3_INTERNAL void test_suDeleteMessage(void) {
	SU_RET_STATUS ret;

	SU_QUEUE_HANDLE queue_handle = suCreateQueue(&ret);
	SU_PORT_HANDLE port_handle = suCreatePortFromQueue(queue_handle, 0xFEED, &ret);

	void *msg = suCreateMessage(1024 * 1024, 0, port_handle, &ret);
	ASSERT_NOT_NULL(msg);
	ASSERT_EQ_INT(SU_OK, ret);

	suDeleteMessage(msg, &ret);
	ASSERT_EQ_INT(SU_OK, ret);
}

EP3_INTERNAL void test_suSendMessage(void) {
	SU_RET_STATUS ret;

	SU_QUEUE_HANDLE queue_handle = suCreateQueue(&ret);
	SU_PORT_HANDLE port_handle = suCreatePortFromQueue(queue_handle, 0xFEED, &ret);

	void *msg = suCreateMessage(1024 * 1024, 0, port_handle, &ret);
	ASSERT_NOT_NULL(msg);
	ASSERT_EQ_INT(SU_OK, ret);

	suSendMessage(msg, port_handle, &ret);
	ASSERT_EQ_INT(SU_OK, ret);
}

EP3_INTERNAL void test_suReceiveMessageFromQueue(void) {
	SU_RET_STATUS ret;

	SU_QUEUE_HANDLE queue_handle = suCreateQueue(&ret);
	void *msg = suReceiveMessageFromQueue(queue_handle, SU_WAIT_FOREVER, &ret);
	ASSERT_NOT_NULL(msg);
	ASSERT_EQ_INT(SU_OK, ret);

	TASK_REACTOR_MSG_T *task_msg = (TASK_REACTOR_MSG_T *) msg;
	ASSERT_EQ_INT(0x20000000UL, task_msg->func_addr);
	ASSERT_EQ_INT(0x30000000UL, task_msg->args_addr);

	suDeleteMessage(msg, &ret);
	ASSERT_EQ_INT(SU_OK, ret);
}

EP3_INTERNAL void test_DL_FsSGetFileSize(void) {
	ASSERT_EQ_INT(0UL, DL_FsSGetFileSize(L"not_found.def", DL_FS_OWNER_RESERVED));
	ASSERT_EQ_INT(1647, DL_FsSGetFileSize(L"ep3.def", DL_FS_OWNER_RESERVED));
}

EP3_INTERNAL void test_DL_FsOpenFile(void) {
	ASSERT_EQ_INT(DL_FS_HANDLE_INVALID, DL_FsOpenFile(NULL, DL_FS_READ_MODE, DL_FS_OWNER_RESERVED));
	ASSERT_EQ_INT(DL_FS_HANDLE_INVALID, DL_FsOpenFile(L"", DL_FS_READ_MODE, DL_FS_OWNER_RESERVED));
	ASSERT_EQ_INT(DL_FS_HANDLE_INVALID, DL_FsOpenFile(L"some.def", DL_FS_READ_MODE, DL_FS_OWNER_RESERVED));
	ASSERT_EQ_INT(0x00, DL_FsOpenFile(L"ep3.def", DL_FS_READ_MODE, DL_FS_OWNER_RESERVED));
	ASSERT_EQ_INT(0x01, DL_FsOpenFile(L"ep3.def", DL_FS_READ_MODE, DL_FS_OWNER_RESERVED));
	ASSERT_EQ_INT(0x02, DL_FsOpenFile(L"some.def", DL_FS_WRITE_MODE, DL_FS_OWNER_RESERVED));
}

EP3_INTERNAL void test_DL_FsCloseFile(void) {
	ASSERT_EQ_INT(DL_FS_RESULT_FAIL, DL_FsCloseFile(DL_FS_HANDLE_INVALID));
	ASSERT_EQ_INT(DL_FS_RESULT_FAIL, DL_FsCloseFile(0x64));
	ASSERT_EQ_INT(DL_FS_RESULT_SUCCESS, DL_FsCloseFile(0x02));
	remove("some.def");
	ASSERT_EQ_INT(DL_FS_RESULT_SUCCESS, DL_FsCloseFile(0x01));
	ASSERT_EQ_INT(DL_FS_RESULT_SUCCESS, DL_FsCloseFile(0x00));
	ASSERT_EQ_INT(DL_FS_RESULT_FAIL, DL_FsCloseFile(0x00));
	ASSERT_EQ_INT(DL_FS_RESULT_FAIL, DL_FsCloseFile(0x01));
}

EP3_INTERNAL void test_DL_FsReadFile(void) {
	const DL_FS_SIZE_T size_1 = DL_FsSGetFileSize(L"ep3.def", DL_FS_OWNER_RESERVED);
	BYTE *memory_1 = malloc(size_1);

	const DL_FS_SIZE_T size_2 = DL_FsSGetFileSize(L"ep3_crlf.def", DL_FS_OWNER_RESERVED);
	BYTE *memory_2 = malloc(size_2);

	const DL_FS_HANDLE_T handle_1 = DL_FsOpenFile(L"ep3.def", DL_FS_READ_MODE, DL_FS_OWNER_RESERVED);
	ASSERT_EQ_INT(0x0000, handle_1);

	const DL_FS_HANDLE_T handle_2 = DL_FsOpenFile(L"ep3_crlf.def", DL_FS_READ_MODE, DL_FS_OWNER_RESERVED);
	ASSERT_EQ_INT(0x0001, handle_2);

	DL_FS_COUNT_T el_1;
	ASSERT_EQ_INT(DL_FS_RESULT_SUCCESS, DL_FsReadFile(memory_1, size_1, 1, handle_1, &el_1));
	ASSERT_EQ_INT(1, el_1);

	DL_FS_COUNT_T el_2;
	ASSERT_EQ_INT(DL_FS_RESULT_SUCCESS, DL_FsReadFile(memory_2, size_2, 1, handle_2, &el_2));
	ASSERT_EQ_INT(1, el_2);

	ASSERT_EQ_INT(DL_FS_RESULT_FAIL, DL_FsReadFile(NULL, size_1, 1, handle_1, &el_1));
	ASSERT_EQ_INT(DL_FS_RESULT_FAIL, DL_FsReadFile(memory_1, 0, 1, handle_1, &el_1));
	ASSERT_EQ_INT(DL_FS_RESULT_FAIL, DL_FsReadFile(memory_1, size_1, 0, handle_1, &el_1));
	ASSERT_EQ_INT(DL_FS_RESULT_FAIL, DL_FsReadFile(memory_1, size_1, 1, DL_FS_HANDLE_INVALID, &el_1));
	ASSERT_EQ_INT(DL_FS_RESULT_FAIL, DL_FsReadFile(memory_1, size_1, 1, (DL_FS_HANDLE_T) 0xFA, &el_1));
	ASSERT_EQ_INT(DL_FS_RESULT_FAIL, DL_FsReadFile(memory_1, size_1, 1, handle_1, NULL));

	ASSERT_EQ_INT('A', memory_1[2]);
	ASSERT_EQ_INT('A', memory_2[2]);

	ASSERT_EQ_INT(DL_FS_RESULT_SUCCESS, DL_FsCloseFile(handle_2));
	ASSERT_EQ_INT(DL_FS_RESULT_SUCCESS, DL_FsCloseFile(handle_1));

	free(memory_2);
	free(memory_1);
}

EP3_INTERNAL void test_DL_FsSeekFile(void) {
	const DL_FS_SIZE_T size_1 = DL_FsSGetFileSize(L"ep3.def", DL_FS_OWNER_RESERVED);
	BYTE *memory_1 = malloc(size_1);

	const DL_FS_SIZE_T size_2 = DL_FsSGetFileSize(L"ep3_crlf.def", DL_FS_OWNER_RESERVED);
	BYTE *memory_2 = malloc(size_2);

	const DL_FS_HANDLE_T handle_1 = DL_FsOpenFile(L"ep3.def", DL_FS_READ_MODE, DL_FS_OWNER_RESERVED);
	ASSERT_EQ_INT(0x0000, handle_1);

	const DL_FS_HANDLE_T handle_2 = DL_FsOpenFile(L"ep3_crlf.def", DL_FS_READ_MODE, DL_FS_OWNER_RESERVED);
	ASSERT_EQ_INT(0x0001, handle_2);

	ASSERT_EQ_INT(DL_FS_RESULT_SUCCESS, DL_FsSeekFile(handle_1, 1000, DL_FS_SEEK_SET));
	ASSERT_EQ_INT(DL_FS_RESULT_SUCCESS, DL_FsSeekFile(handle_2, 1000, DL_FS_SEEK_SET));

	ASSERT_EQ_INT(DL_FS_RESULT_FAIL, DL_FsSeekFile(DL_FS_HANDLE_INVALID, 1000, DL_FS_SEEK_SET));
	ASSERT_EQ_INT(DL_FS_RESULT_FAIL, DL_FsSeekFile((DL_FS_HANDLE_T) 0xFA, 1000, DL_FS_SEEK_SET));
	ASSERT_EQ_INT(DL_FS_RESULT_FAIL, DL_FsSeekFile(handle_2, 1000, (DL_FS_SEEK_FROM_T) 3));

	DL_FS_COUNT_T el_1;
	ASSERT_EQ_INT(DL_FS_RESULT_SUCCESS, DL_FsReadFile(memory_1, size_1 - 1000, 1, handle_1, &el_1));
	ASSERT_EQ_INT(1, el_1);
	memory_1[size_1 - 1000] = ASCII_NULL;

	DL_FS_COUNT_T el_2;
	ASSERT_EQ_INT(DL_FS_RESULT_SUCCESS, DL_FsReadFile(memory_2, size_2 - 1000, 1, handle_2, &el_2));
	ASSERT_EQ_INT(1, el_2);
	memory_2[size_2 - 1000] = ASCII_NULL;

	ASSERT_EQ_INT('0', memory_1[0]);
	ASSERT_EQ_INT('x', memory_1[1]);
	ASSERT_EQ_INT('0', memory_1[2]);

	ASSERT_EQ_INT('a', memory_2[0]);
	ASSERT_EQ_INT('t', memory_2[1]);
	ASSERT_EQ_INT('e', memory_2[2]);

	ASSERT_EQ_INT(DL_FS_RESULT_SUCCESS, DL_FsCloseFile(handle_2));
	ASSERT_EQ_INT(DL_FS_RESULT_SUCCESS, DL_FsCloseFile(handle_1));

	free(memory_2);
	free(memory_1);
}

EP3_INTERNAL void test_DL_FsWriteFile(void) {
	const DL_FS_SIZE_T size_1 = 32;
	const DL_FS_SIZE_T size_2 = 64;
	const DL_FS_SIZE_T size_3 = 64;
	BYTE *memory_1 = malloc(size_1);
	BYTE *memory_2 = malloc(size_2);
	BYTE *memory_3 = malloc(size_3);
	BYTE *memory_read_1 = malloc(size_1);
	BYTE *memory_read_2 = malloc(size_2);
	BYTE *memory_read_3 = malloc(size_3);
	memset(memory_1, 'a', size_1);
	memset(memory_2, 'b', size_2);
	memset(memory_3, 'c', size_3);

	DL_FS_HANDLE_T handle_1 = DL_FsOpenFile(L"test_1.bin", DL_FS_WRITE_MODE, DL_FS_OWNER_RESERVED);
	ASSERT_EQ_INT(0x0000, handle_1);
	DL_FS_COUNT_T el_1;
	ASSERT_EQ_INT(DL_FS_RESULT_SUCCESS, DL_FsWriteFile(memory_1, size_1, 1, handle_1, &el_1));
	ASSERT_EQ_INT(1, el_1);

	ASSERT_EQ_INT(DL_FS_RESULT_FAIL, DL_FsWriteFile(NULL, size_1, 1, handle_1, &el_1));
	ASSERT_EQ_INT(DL_FS_RESULT_FAIL, DL_FsWriteFile(memory_1, 0, 1, handle_1, &el_1));
	ASSERT_EQ_INT(DL_FS_RESULT_FAIL, DL_FsWriteFile(memory_1, size_1, 0, handle_1, &el_1));
	ASSERT_EQ_INT(DL_FS_RESULT_FAIL, DL_FsWriteFile(memory_1, size_1, 1, DL_FS_HANDLE_INVALID, &el_1));
	ASSERT_EQ_INT(DL_FS_RESULT_FAIL, DL_FsWriteFile(memory_1, size_1, 1, (DL_FS_HANDLE_T) 0xFA, &el_1));
	ASSERT_EQ_INT(DL_FS_RESULT_FAIL, DL_FsWriteFile(memory_1, size_1, 1, handle_1, NULL));

	ASSERT_EQ_INT(DL_FS_RESULT_SUCCESS, DL_FsCloseFile(handle_1));

	DL_FS_HANDLE_T handle_2 = DL_FsOpenFile(L"test_2.bin", DL_FS_WRITE_MODE, DL_FS_OWNER_RESERVED);
	ASSERT_EQ_INT(0x0000, handle_2);
	DL_FS_COUNT_T el_2;
	ASSERT_EQ_INT(DL_FS_RESULT_SUCCESS, DL_FsWriteFile(memory_2, size_2, 1, handle_2, &el_2));
	ASSERT_EQ_INT(1, el_2);
	ASSERT_EQ_INT(DL_FS_RESULT_SUCCESS, DL_FsCloseFile(handle_2));

	handle_1 = DL_FsOpenFile(L"test_1.bin", DL_FS_READ_MODE, DL_FS_OWNER_RESERVED);
	ASSERT_EQ_INT(0x0000, handle_1);
	DL_FS_COUNT_T elr_1;
	ASSERT_EQ_INT(DL_FS_RESULT_SUCCESS, DL_FsReadFile(memory_read_1, size_1, 1, handle_1, &elr_1));
	ASSERT_EQ_INT(1, elr_1);
	ASSERT_EQ_INT(DL_FS_RESULT_SUCCESS, DL_FsCloseFile(handle_1));

	handle_2 = DL_FsOpenFile(L"test_2.bin", DL_FS_READ_MODE, DL_FS_OWNER_RESERVED);
	ASSERT_EQ_INT(0x0000, handle_2);
	DL_FS_COUNT_T elr_2;
	ASSERT_EQ_INT(DL_FS_RESULT_SUCCESS, DL_FsReadFile(memory_read_2, size_2, 1, handle_2, &elr_2));
	ASSERT_EQ_INT(1, elr_2);
	ASSERT_EQ_INT(DL_FS_RESULT_SUCCESS, DL_FsCloseFile(handle_2));

	ASSERT_EQ_INT('a', memory_read_1[0]);
	ASSERT_EQ_INT('a', memory_read_1[size_1 / 2]);
	ASSERT_EQ_INT('a', memory_read_1[size_1 - 1]);
	ASSERT_EQ_INT('b', memory_read_2[0]);
	ASSERT_EQ_INT('b', memory_read_2[size_2 / 2]);
	ASSERT_EQ_INT('b', memory_read_2[size_2 - 1]);

	DL_FS_HANDLE_T handle_3 = DL_FsOpenFile(L"test_2.bin", DL_FS_WRITE_MODE, DL_FS_OWNER_RESERVED);
	ASSERT_EQ_INT(0x0000, handle_3);

	DL_FS_COUNT_T el_3;
	ASSERT_EQ_INT(DL_FS_RESULT_SUCCESS, DL_FsWriteFile(memory_3, size_3, 1, handle_3, &el_3));
	ASSERT_EQ_INT(1, el_3);
	ASSERT_EQ_INT(DL_FS_RESULT_SUCCESS, DL_FsCloseFile(handle_3));

	handle_3 = DL_FsOpenFile(L"test_2.bin", DL_FS_READ_MODE, DL_FS_OWNER_RESERVED);
	ASSERT_EQ_INT(0x0000, handle_3);
	DL_FS_COUNT_T elr_3;
	ASSERT_EQ_INT(DL_FS_RESULT_SUCCESS, DL_FsReadFile(memory_read_3, size_3, 1, handle_3, &elr_3));
	ASSERT_EQ_INT(1, elr_3);
	ASSERT_EQ_INT(DL_FS_RESULT_SUCCESS, DL_FsCloseFile(handle_3));

	ASSERT_EQ_INT('c', memory_read_3[0]);
	ASSERT_EQ_INT('c', memory_read_3[size_2 / 2]);
	ASSERT_EQ_INT('c', memory_read_3[size_2 - 1]);

	free(memory_read_3);
	free(memory_read_2);
	free(memory_read_1);
	free(memory_3);
	free(memory_2);
	free(memory_1);
}

EP3_INTERNAL void test_DL_FsDeleteFile(void) {
	ASSERT_EQ_INT(DL_FS_RESULT_FAIL, DL_FsDeleteFile(L"not_found.bin", DL_FS_OWNER_RESERVED));
	ASSERT_EQ_INT(DL_FS_RESULT_SUCCESS, DL_FsDeleteFile(L"test_1.bin", DL_FS_OWNER_RESERVED));
	ASSERT_EQ_INT(DL_FS_RESULT_SUCCESS, DL_FsDeleteFile(L"test_2.bin", DL_FS_OWNER_RESERVED));
}

EP3_INTERNAL void test_AFW_InquireRoutingStackByRegId(void) {
	ASSERT_EQ_INT(SYN_FAIL, AFW_InquireRoutingStackByRegId(0x0000));
}

EP3_INTERNAL void test_AFW_GetEv(void) {
	const AFW_EVENT_T *ev = AFW_GetEv(NULL);
	ASSERT_NOT_NULL(ev);
	ASSERT_NOT_NULL(ev->ev_auxd);
	ASSERT_EQ_INT(VIEWER_STARTUP_EVENT, ev->ev_code);
	ASSERT_EQ_INT(VIEWER_TITLE_MAX_LENGTH + VIEWER_MESSAGE_MAX_LENGTH, ev->ev_bsize);
	ASSERT_EQ_STR("Title", (const char *) ev->ev_auxd);
	ASSERT_EQ_STR("Message", ((const char *) ev->ev_auxd) + VIEWER_TITLE_MAX_LENGTH);
}

EP3_INTERNAL void test_AFW_CreateInternalQueuedEvPriv(void) {
	ASSERT_EQ_INT(SYN_SUCCESS, AFW_CreateInternalQueuedEvPriv(
		0x00000000UL, 0x00000000UL, 0x00000000UL, 0x00,
		0x00000000UL, NULL, 0x00, 0x0000, NULL, 0x00
	));

	BYTE *data = (BYTE *) malloc(1024);
	memset(data, 'Z', 1024);
	ASSERT_EQ_INT(SYN_SUCCESS, AFW_CreateInternalQueuedEvPriv(
		0x00000000UL, 0x00000000UL, 0x00000000UL, 0x00,
		0x00000000UL, NULL, AFW_BUF_FLAG_READ_ONLY, 1024, data, 0x00
	));
	ASSERT_NOT_NULL(data);
	ASSERT_EQ_INT('Z', data[0]);

	ASSERT_EQ_INT(SYN_SUCCESS, AFW_CreateInternalQueuedEvPriv(
		0x00000000UL, 0x00000000UL, 0x00000000UL, 0x00,
		0x00000000UL, NULL, AFW_BUF_FLAG_CONSUME, 1024, data, 0x00
	));
	ASSERT_EQ_INT(0, data[0]);
}

EP3_INTERNAL void test_APP_Register(void) {
	ASSERT_EQ_INT(SYN_SUCCESS, APP_Register(NULL, 0x00, NULL, 0x00, NULL));
}

EP3_INTERNAL void test_APP_InitAppData(void) {
	const APP_INSTANCE_DATA_T *appd = APP_InitAppData(
		NULL, 0x00000000UL, 0x0000, 0x00000000UL, 0x0000, 0x00000000UL, 0x00, 0x00, 0x00
	);
	ASSERT_NOT_NULL(appd);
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

EP3_INTERNAL void test_APP_CALC_MainRegister(void) {
	APP_CALC_MainRegister();
}

EP3_INTERNAL void test_P2K_EP3_Host_Stubs(void) {
	RUN_TEST(test_BSG_Base_Global_Host);

	RUN_TEST(test_suAllocMem);
	RUN_TEST(test_suFreeMem);
	RUN_TEST(test_suCreateQueue);
	RUN_TEST(test_suCreatePortFromQueue);
	RUN_TEST(test_suRegisterName);
	RUN_TEST(test_suFindName);
	RUN_TEST(test_suCreateMessage);
	RUN_TEST(test_suDeleteMessage);
	RUN_TEST(test_suSendMessage);
	RUN_TEST(test_suReceiveMessageFromQueue);

	RUN_TEST(test_DL_FsSGetFileSize);
	RUN_TEST(test_DL_FsOpenFile);
	RUN_TEST(test_DL_FsCloseFile);
	RUN_TEST(test_DL_FsReadFile);
	RUN_TEST(test_DL_FsSeekFile);
	RUN_TEST(test_DL_FsWriteFile);
	RUN_TEST(test_DL_FsDeleteFile);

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

	RUN_TEST(test_APP_CALC_MainRegister);
}

int main(void) {
	test_P2K_EP3_Host_Stubs();
	return RESULT_OK;
}
