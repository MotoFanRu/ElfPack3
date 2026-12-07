#include <P2K_SDK_Base.h>
#include <P2K_DL_File_System.h>
#include <P2K_UIS_Ustring_Portable.h>

#include <P2K_Logger.h>

#include <P2K_EP3_Base.h>
#include <P2K_EP3_Memory.h>
#include <P2K_EP3_File_System.h>

#include <P2K_EP3_Test.h>

EP3_INTERNAL void test_FS_Check_Path_Length(void) {
	const WCHAR *path_01 = NULL;
	const WCHAR *path_02 = L"";
	const WCHAR *path_03 =
		L"/b/mobile/audio/long_long_long_long_long_long_long_long_long"
		L"_long_long_long_long_long_long_long_long_long_long_long_long"
		L"_long_long_long_long_long_long_long_long_long_long_long_long"
		L"_long_long_long_long_long_long_long_long_long_long_long_long"
		L"_long_long_lo"
	;
	ASSERT_FALSE(FS_Check_Path_Length(path_01));
	ASSERT_FALSE(FS_Check_Path_Length(path_02));
	ASSERT_FALSE(FS_Check_Path_Length(path_03));
}

EP3_INTERNAL void test_FS_Check_Open_File(void) {
	SIZE_T max_size = 0x1000; /* 4 KB */;
	DL_FS_SIZE_T size;
	DL_FS_HANDLE_T handle_1;
	DL_FS_HANDLE_T handle_2;

	ASSERT_EQ_INT(
		STATUS_FST_FAIL_ARGS_NULL, FS_Check_Open_File(NULL, &size, max_size, DL_FS_READ_MODE, L"ep3.def")
	);
	ASSERT_EQ_INT(
		STATUS_FST_FAIL_ARGS_NULL, FS_Check_Open_File(&handle_1, NULL, max_size, DL_FS_READ_MODE, L"ep3.def")
	);
	ASSERT_EQ_INT(
		STATUS_FST_FAIL_FILE_PATH_LENGTH, FS_Check_Open_File(&handle_1, &size, max_size, DL_FS_READ_MODE, NULL)
	);
	ASSERT_EQ_INT(
		STATUS_FST_FAIL_FILE_PATH_LENGTH, FS_Check_Open_File(&handle_1, &size, max_size, DL_FS_READ_MODE, L"")
	);

	ASSERT_EQ_INT(
		STATUS_FST_FAIL_FILE_TOO_SMALL_OR_NOT_EXIST,
		FS_Check_Open_File(&handle_1, &size, max_size, DL_FS_READ_MODE, L"not_found.cfg"
	));
	ASSERT_EQ_INT(
		STATUS_FST_FAIL_FILE_TOO_SMALL_OR_NOT_EXIST,
		FS_Check_Open_File(&handle_1, &size, max_size, DL_FS_READ_MODE, L"ep3_small.cfg"
	));

	ASSERT_EQ_INT(STATUS_FST_OK, FS_Check_Open_File(&handle_1, &size, max_size, DL_FS_READ_MODE, L"ep3.def"));
	ASSERT_EQ_INT(1647, size);
	ASSERT_EQ_INT(0x0000, handle_1);

	max_size = 0x1000; /* 4 KB */
	ASSERT_EQ_INT(STATUS_FST_OK, FS_Check_Open_File(&handle_2, &size, max_size, DL_FS_READ_MODE, L"ep3_crlf.def"));
	ASSERT_EQ_INT(1706, size);
	ASSERT_EQ_INT(0x0001, handle_2);

	ASSERT_EQ_INT(DL_FS_RESULT_SUCCESS, DL_FsCloseFile(handle_1));
	ASSERT_EQ_INT(DL_FS_RESULT_SUCCESS, DL_FsCloseFile(handle_2));

	max_size = 0; /* 4 KB */
	ASSERT_EQ_INT(STATUS_FST_OK, FS_Check_Open_File(&handle_1, &size, max_size, DL_FS_READ_MODE, L"ep3_small.cfg"));
	ASSERT_EQ_INT(2, size);
	ASSERT_EQ_INT(0x0000, handle_1);
	ASSERT_EQ_INT(DL_FS_RESULT_SUCCESS, DL_FsCloseFile(handle_1));

	max_size = 0x1000; /* 4 KB */
	ASSERT_EQ_INT(
		STATUS_FST_FAIL_FILE_TOO_SMALL_OR_NOT_EXIST,
		FS_Check_Open_File(&handle_1, &size, max_size, DL_FS_WRITE_MODE, L"test_3.bin")
	);

	max_size = 0; /* 4 KB */
	ASSERT_EQ_INT(STATUS_FST_OK, FS_Check_Open_File(&handle_1, &size, max_size, DL_FS_WRITE_MODE, L"test_3.bin"));
	ASSERT_EQ_INT(0, size);
	ASSERT_EQ_INT(0x0000, handle_1);
	ASSERT_EQ_INT(DL_FS_RESULT_SUCCESS, DL_FsCloseFile(handle_1));

	ASSERT_EQ_INT(DL_FS_RESULT_SUCCESS, DL_FsDeleteFile(L"test_3.bin", DL_FS_OWNER_RESERVED));
}

EP3_INTERNAL void test_FS_Load_Binary_File(void) {
	LOAD_ARGS_T args = { 0 };

	ASSERT_EQ_INT(STATUS_FST_FAIL_ARGS_NULL, FS_Load_Binary_File(NULL));

	args.load_mode = LOAD_MODE_ALLOC;
	ASSERT_EQ_INT(STATUS_FST_FAIL_ARGS_EMPTY, FS_Load_Binary_File(&args));

	args.fpath = L"";
	args.load_mode = LOAD_MODE_ALLOC;
	ASSERT_EQ_INT(STATUS_FST_FAIL_ARGS_EMPTY, FS_Load_Binary_File(&args));

	args.fpath = L"ep3.def";
	args.load_mode = LOAD_MODE_NONE;
	ASSERT_EQ_INT(STATUS_FST_FAIL_ARGS_WRONG, FS_Load_Binary_File(&args));

	args.fpath = L"ep3.def";
	args.load_mode = LOAD_MODE_CLONE;
	ASSERT_EQ_INT(STATUS_FST_FAIL_ARGS_WRONG, FS_Load_Binary_File(&args));

	args.fpath = L"ep3.def";
	args.load_mode = (LOAD_MODE_T) 5;
	ASSERT_EQ_INT(STATUS_FST_FAIL_ARGS_WRONG, FS_Load_Binary_File(&args));

	args.fpath = L"ep3.def";
	args.load_mode = LOAD_MODE_NONE;
	args.load_addr = (ADDR) 0x10000002;
	ASSERT_EQ_INT(STATUS_FST_FAIL_ADDR_UNALIGNED, FS_Load_Binary_File(&args));

	args.fpath = L"ep3.def";
	args.load_mode = LOAD_MODE_CLONE;
	args.load_addr = (ADDR) 0x10000002;
	ASSERT_EQ_INT(STATUS_FST_FAIL_ADDR_UNALIGNED, FS_Load_Binary_File(&args));

	__attribute__((aligned(4)))
	BYTE buffer[4096];

	args.fpath = L"ep3.def";
	args.load_mode = LOAD_MODE_NONE;
	args.load_addr = (ADDR) buffer;
	ASSERT_EQ_INT(STATUS_FST_OK, FS_Load_Binary_File(&args));
	L("[EP3 FST I T]: load_addr=" PRI_ADDR "\n", (ADDR) args.load_addr);
	L("[EP3 FST I T]: save_addr=" PRI_ADDR "\n", (ADDR) args.save_addr);
	L("[EP3 FST I T]: load_size=%d\n", args.load_size);
	ASSERT_EQ_INT('A', ((BYTE *) args.load_addr)[2]);
	memset(buffer, 0, 4096);

	args.fpath = L"ep3.def";
	args.load_mode = LOAD_MODE_ALLOC;
	args.load_addr = NULL_ADDR;
	ASSERT_EQ_INT(STATUS_FST_OK, FS_Load_Binary_File(&args));
	L("[EP3 FST I T]: load_addr=" PRI_ADDR "\n", (ADDR) args.load_addr);
	L("[EP3 FST I T]: save_addr=" PRI_ADDR "\n", (ADDR) args.save_addr);
	L("[EP3 FST I T]: load_size=%d\n", args.load_size);
	ASSERT_EQ_INT('A', ((BYTE *) args.load_addr)[2]);
	MEM_Free((void *) args.load_addr);

	args.fpath = L"ep3.def";
	args.load_mode = LOAD_MODE_CLONE;
	args.load_addr = (ADDR) buffer;
	memset(buffer, 'Z', 4096);
	ASSERT_EQ_INT(STATUS_FST_OK, FS_Load_Binary_File(&args));

	L("[EP3 FST I T]: load_addr=" PRI_ADDR "\n", (ADDR) args.load_addr);
	L("[EP3 FST I T]: save_addr=" PRI_ADDR "\n", (ADDR) args.save_addr);
	L("[EP3 FST I T]: load_size=%d\n", args.load_size);
	ASSERT_EQ_INT('A', ((BYTE *) args.load_addr)[2]);
	ASSERT_EQ_INT('Z', ((BYTE *) args.save_addr)[2]);
	MEM_Restore((void *) args.load_addr, (void *) args.save_addr, (SIZE_T) args.load_size);
	ASSERT_EQ_INT('Z', ((BYTE *) args.load_addr)[2]);
	memset(buffer, 0, 4096);
}

EP3_INTERNAL void test_FS_Load_Text_File(void) {
	LOAD_ARGS_T args = { 0 };

	ASSERT_EQ_INT(STATUS_FST_FAIL_ARGS_NULL, FS_Load_Text_File(NULL));

	args.load_mode = LOAD_MODE_ALLOC;
	ASSERT_EQ_INT(STATUS_FST_FAIL_ARGS_EMPTY, FS_Load_Text_File(&args));

	args.fpath = L"";
	args.load_mode = LOAD_MODE_ALLOC;
	ASSERT_EQ_INT(STATUS_FST_FAIL_ARGS_EMPTY, FS_Load_Text_File(&args));

	args.fpath = L"ep3.def";
	args.load_mode = LOAD_MODE_NONE;
	ASSERT_EQ_INT(STATUS_FST_FAIL_ARGS_WRONG, FS_Load_Text_File(&args));

	args.fpath = L"ep3.def";
	args.load_mode = LOAD_MODE_CLONE;
	ASSERT_EQ_INT(STATUS_FST_FAIL_ARGS_WRONG, FS_Load_Text_File(&args));

	args.fpath = L"ep3.def";
	args.load_mode = (LOAD_MODE_T) 5;
	ASSERT_EQ_INT(STATUS_FST_FAIL_ARGS_WRONG, FS_Load_Text_File(&args));

	args.fpath = L"ep3.def";
	args.load_mode = LOAD_MODE_ALLOC;
	ASSERT_EQ_INT(STATUS_FST_OK, FS_Load_Text_File(&args));
	L("[EP3 FST I T]: load_addr=" PRI_ADDR "\n", (ADDR) args.load_addr);
	L("[EP3 FST I T]: load_size=%d\n", args.load_size);
	ASSERT_EQ_INT('A', ((BYTE *) args.load_addr)[2]);
	MEM_Free((void *) args.load_addr);

	args.fpath = L"ep3_no_lf.def";
	args.load_mode = LOAD_MODE_ALLOC;
	ASSERT_EQ_INT(STATUS_FST_OK, FS_Load_Text_File(&args));
	L("[EP3 FST I T]: load_addr=" PRI_ADDR "\n", (ADDR) args.load_addr);
	L("[EP3 FST I T]: load_size=%d\n", args.load_size);
	ASSERT_EQ_INT('A', ((BYTE *) args.load_addr)[2]);
	MEM_Free((void *) args.load_addr);
}

EP3_INTERNAL void test_FS_Save_File(void) {
	BYTE data[4096];
	memset(data, 'D', 4096);

	ASSERT_EQ_INT(STATUS_FST_FAIL_ARGS_EMPTY, FS_Save_File(NULL, NULL, 0UL));
	ASSERT_EQ_INT(STATUS_FST_FAIL_ARGS_EMPTY, FS_Save_File(NULL, data, 4096));
	ASSERT_EQ_INT(STATUS_FST_FAIL_ARGS_EMPTY, FS_Save_File(L"", data, 4096));
	ASSERT_EQ_INT(STATUS_FST_FAIL_ARGS_WRONG, FS_Save_File(L"test", data, 0UL));

	ASSERT_EQ_INT(STATUS_FST_OK, FS_Save_File(L"test.data", data, 4096));

	LOAD_ARGS_T args = { 0 };
	__attribute__((aligned(4)))
	BYTE buffer[4096];
	args.fpath = L"test.data";
	args.load_mode = LOAD_MODE_NONE;
	args.load_addr = (ADDR) buffer;
	ASSERT_EQ_INT(STATUS_FST_OK, FS_Load_Binary_File(&args));
	ASSERT_EQ_INT('D', ((BYTE *) args.load_addr)[0]);
	ASSERT_EQ_INT('D', ((BYTE *) args.load_addr)[4096 / 2]);
	ASSERT_EQ_INT('D', ((BYTE *) args.load_addr)[4096 - 1]);

	ASSERT_EQ_INT(DL_FS_RESULT_SUCCESS, DL_FsDeleteFile(L"test.data", DL_FS_OWNER_RESERVED));
}

EP3_INTERNAL void test_FS_Find_Component(void) {
	char out_path_a[FS_COMPONENT_PATH_MAX] = { ASCII_NULL };
	WCHAR out_path_w[FS_COMPONENT_PATH_MAX] = { UNICODE_NULL };

	ASSERT_EQ_INT(STATUS_FST_FAIL_ARGS_NULL, FS_Find_Component(NULL, EP3_ELF_DEF_NAME));
	ASSERT_EQ_INT(UNICODE_NULL, out_path_w[0]);
	ASSERT_EQ_INT(STATUS_FST_FAIL_ARGS_EMPTY, FS_Find_Component(out_path_w, NULL));
	ASSERT_EQ_INT(UNICODE_NULL, out_path_w[0]);
	ASSERT_EQ_INT(STATUS_FST_FAIL_ARGS_EMPTY, FS_Find_Component(out_path_w, ""));
	ASSERT_EQ_INT(UNICODE_NULL, out_path_w[0]);
	ASSERT_EQ_INT(STATUS_FST_FAIL_FILE_TOO_SMALL_OR_NOT_EXIST, FS_Find_Component(out_path_w, "not_found.def"));
	ASSERT_EQ_INT(UNICODE_NULL, out_path_w[0]);

	ASSERT_EQ_INT(STATUS_FST_OK, FS_Find_Component(out_path_w, EP3_ELF_DEF_NAME));
	ASSERT_EQ_INT(L'e', out_path_w[0]);
	PORTABLE_u_utoa(out_path_w, out_path_a);
	ASSERT_EQ_STR("ep3.def", out_path_a);
}

EP3_INTERNAL void test_P2K_EP3_File_System(void) {
	RUN_TEST(test_FS_Check_Path_Length);
	RUN_TEST(test_FS_Check_Open_File);

	RUN_TEST(test_FS_Load_Binary_File);
	RUN_TEST(test_FS_Load_Text_File);
	RUN_TEST(test_FS_Save_File);

	RUN_TEST(test_FS_Find_Component);
}

int main(void) {
	test_P2K_EP3_File_System();
	return RESULT_OK;
}
