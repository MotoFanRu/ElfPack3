#include <P2K_SDK_Base.h>
#include <P2K_UIS_Ustring_Portable.h>
#include <P2K_DL_File_System.h>

#include <P2K_Logger.h>

#include <P2K_EP3_Base.h>
#include <P2K_EP3_Memory.h>
#include <P2K_EP3_File_System.h>

#include <P2K_EP3_Test.h>

EP3_INTERNAL void test_FS_Check_Open_File(void) {
	DL_FS_SIZE_T size;
	DL_FS_HANDLE_T handle_1;
	DL_FS_HANDLE_T handle_2;

	ASSERT_EQ_INT(STATUS_FS_FAIL_ARGS_NULL, FS_Check_Open_File(NULL, &size, DL_FS_READ_MODE, TRUE, L"ep3.def"));
	ASSERT_EQ_INT(STATUS_FS_FAIL_ARGS_NULL, FS_Check_Open_File(&handle_1, NULL, DL_FS_READ_MODE, TRUE, L"ep3.def"));
	ASSERT_EQ_INT(STATUS_FS_FAIL_ARGS_EMPTY, FS_Check_Open_File(&handle_1, &size, DL_FS_READ_MODE, TRUE, NULL));
	ASSERT_EQ_INT(STATUS_FS_FAIL_ARGS_EMPTY, FS_Check_Open_File(&handle_1, &size, DL_FS_READ_MODE, TRUE, L""));

	ASSERT_EQ_INT(
		STATUS_FS_FAIL_FILE_NOT_FOUND,
		FS_Check_Open_File(&handle_1, &size, DL_FS_READ_MODE, TRUE, L"not_found.cfg"
	));
	ASSERT_EQ_INT(
		STATUS_FS_FAIL_FILE_TOO_SMALL,
		FS_Check_Open_File(&handle_1, &size, DL_FS_READ_MODE, TRUE, L"ep3_small.cfg"
	));

	ASSERT_EQ_INT(STATUS_FS_OK, FS_Check_Open_File(&handle_1, &size, DL_FS_READ_MODE, TRUE, L"ep3.def"));
	ASSERT_EQ_INT(1647, size);
	ASSERT_EQ_INT(0x0000, handle_1);

	ASSERT_EQ_INT(STATUS_FS_OK, FS_Check_Open_File(&handle_2, &size, DL_FS_READ_MODE, TRUE, L"ep3_crlf.def"));
	ASSERT_EQ_INT(1706, size);
	ASSERT_EQ_INT(0x0001, handle_2);

	ASSERT_EQ_INT(DL_FS_RESULT_SUCCESS, DL_FsCloseFile(handle_1));
	ASSERT_EQ_INT(DL_FS_RESULT_SUCCESS, DL_FsCloseFile(handle_2));

	ASSERT_EQ_INT(STATUS_FS_OK, FS_Check_Open_File(&handle_1, &size, DL_FS_READ_MODE, FALSE, L"ep3_small.cfg"));
	ASSERT_EQ_INT(10, size);
	ASSERT_EQ_INT(0x0000, handle_1);
	ASSERT_EQ_INT(DL_FS_RESULT_SUCCESS, DL_FsCloseFile(handle_1));

	ASSERT_EQ_INT(STATUS_FS_FAIL_FILE_NOT_FOUND, FS_Check_Open_File(&handle_1, &size, DL_FS_WRITE_MODE, TRUE, L"test_3.bin"));
	ASSERT_EQ_INT(STATUS_FS_OK, FS_Check_Open_File(&handle_1, &size, DL_FS_WRITE_MODE, FALSE, L"test_3.bin"));
	ASSERT_EQ_INT(0, size);
	ASSERT_EQ_INT(0x0000, handle_1);
	ASSERT_EQ_INT(DL_FS_RESULT_SUCCESS, DL_FsCloseFile(handle_1));

	ASSERT_EQ_INT(DL_FS_RESULT_SUCCESS, DL_FsDeleteFile(L"test_3.bin", DL_FS_OWNER_RESERVED));
}

EP3_INTERNAL void test_FS_Load_Binary_File(void) {
	LOAD_ARGS_T args = { 0 };

	ASSERT_EQ_INT(STATUS_FS_FAIL_ARGS_NULL, FS_Load_Binary_File(NULL));

	args.load_mode = LOAD_MODE_ALLOC;
	ASSERT_EQ_INT(STATUS_FS_FAIL_ARGS_EMPTY, FS_Load_Binary_File(&args));

	args.fpath = L"";
	args.load_mode = LOAD_MODE_ALLOC;
	ASSERT_EQ_INT(STATUS_FS_FAIL_ARGS_EMPTY, FS_Load_Binary_File(&args));

	args.fpath = L"ep3.def";
	args.load_mode = LOAD_MODE_NONE;
	ASSERT_EQ_INT(STATUS_FS_FAIL_ARGS_WRONG, FS_Load_Binary_File(&args));

	args.fpath = L"ep3.def";
	args.load_mode = LOAD_MODE_CLONE;
	ASSERT_EQ_INT(STATUS_FS_FAIL_ARGS_WRONG, FS_Load_Binary_File(&args));

	args.fpath = L"ep3.def";
	args.load_mode = (LOAD_MODE_T) 5;
	ASSERT_EQ_INT(STATUS_FS_FAIL_ARGS_WRONG, FS_Load_Binary_File(&args));

	args.fpath = L"ep3.def";
	args.load_mode = LOAD_MODE_NONE;
	args.load_addr = (ADDR) 0x10000002;
	ASSERT_EQ_INT(STATUS_FS_FAIL_ADDR_UNALIGNED, FS_Load_Binary_File(&args));

	args.fpath = L"ep3.def";
	args.load_mode = LOAD_MODE_CLONE;
	args.load_addr = (ADDR) 0x10000002;
	ASSERT_EQ_INT(STATUS_FS_FAIL_ADDR_UNALIGNED, FS_Load_Binary_File(&args));

	__attribute__((aligned(4)))
	BYTE buffer[4096];

	args.fpath = L"ep3.def";
	args.load_mode = LOAD_MODE_NONE;
	args.load_addr = (ADDR) buffer;
	ASSERT_EQ_INT(STATUS_FS_OK, FS_Load_Binary_File(&args));
	D("[T E3 FS D]: load_addr=" PRI_ADDR "\n", (ADDR) args.load_addr);
	D("[T E3 FS D]: save_addr=" PRI_ADDR "\n", (ADDR) args.save_addr);
	D("[T E3 FS D]: load_size=%d\n", args.load_size);
	ASSERT_EQ_INT('A', ((BYTE *) args.load_addr)[2]);
	memset(buffer, 0, 4096);

	args.fpath = L"ep3.def";
	args.load_mode = LOAD_MODE_ALLOC;
	args.load_addr = NULL_ADDR;
	ASSERT_EQ_INT(STATUS_FS_OK, FS_Load_Binary_File(&args));
	D("[T E3 FS D]: load_addr=" PRI_ADDR "\n", (ADDR) args.load_addr);
	D("[T E3 FS D]: save_addr=" PRI_ADDR "\n", (ADDR) args.save_addr);
	D("[T E3 FS D]: load_size=%d\n", args.load_size);
	ASSERT_EQ_INT('A', ((BYTE *) args.load_addr)[2]);
	MEM_Free((void *) args.load_addr);

	args.fpath = L"ep3.def";
	args.load_mode = LOAD_MODE_CLONE;
	args.load_addr = (ADDR) buffer;
	memset(buffer, 'Z', 4096);
	ASSERT_EQ_INT(STATUS_FS_OK, FS_Load_Binary_File(&args));

	D("[T E3 FS D]: load_addr=" PRI_ADDR "\n", (ADDR) args.load_addr);
	D("[T E3 FS D]: save_addr=" PRI_ADDR "\n", (ADDR) args.save_addr);
	D("[T E3 FS D]: load_size=%d\n", args.load_size);
	ASSERT_EQ_INT('A', ((BYTE *) args.load_addr)[2]);
	ASSERT_EQ_INT('Z', ((BYTE *) args.save_addr)[2]);
	MEM_Restore((void *) args.load_addr, (void *) args.save_addr, (SIZE_T) args.load_size);
	ASSERT_EQ_INT('Z', ((BYTE *) args.load_addr)[2]);
	memset(buffer, 0, 4096);
}

EP3_INTERNAL void test_FS_Load_Text_File(void) {
	LOAD_ARGS_T args = { 0 };

	ASSERT_EQ_INT(STATUS_FS_FAIL_ARGS_NULL, FS_Load_Text_File(NULL));

	args.load_mode = LOAD_MODE_ALLOC;
	ASSERT_EQ_INT(STATUS_FS_FAIL_ARGS_EMPTY, FS_Load_Text_File(&args));

	args.fpath = L"";
	args.load_mode = LOAD_MODE_ALLOC;
	ASSERT_EQ_INT(STATUS_FS_FAIL_ARGS_EMPTY, FS_Load_Text_File(&args));

	args.fpath = L"ep3.def";
	args.load_mode = LOAD_MODE_NONE;
	ASSERT_EQ_INT(STATUS_FS_FAIL_ARGS_WRONG, FS_Load_Text_File(&args));

	args.fpath = L"ep3.def";
	args.load_mode = LOAD_MODE_CLONE;
	ASSERT_EQ_INT(STATUS_FS_FAIL_ARGS_WRONG, FS_Load_Text_File(&args));

	args.fpath = L"ep3.def";
	args.load_mode = (LOAD_MODE_T) 5;
	ASSERT_EQ_INT(STATUS_FS_FAIL_ARGS_WRONG, FS_Load_Text_File(&args));

	args.fpath = L"ep3.def";
	args.load_mode = LOAD_MODE_ALLOC;
	ASSERT_EQ_INT(STATUS_FS_OK, FS_Load_Text_File(&args));
	D("[T E3 FS D]: load_addr=" PRI_ADDR "\n", (ADDR) args.load_addr);
	D("[T E3 FS D]: load_size=%d\n", args.load_size);
	ASSERT_EQ_INT('A', ((BYTE *) args.load_addr)[2]);
	MEM_Free((void *) args.load_addr);

	args.fpath = L"ep3_no_lf.def";
	args.load_mode = LOAD_MODE_ALLOC;
	ASSERT_EQ_INT(STATUS_FS_OK, FS_Load_Text_File(&args));
	D("[T E3 FS D]: load_addr=" PRI_ADDR "\n", (ADDR) args.load_addr);
	D("[T E3 FS D]: load_size=%d\n", args.load_size);
	ASSERT_EQ_INT('A', ((BYTE *) args.load_addr)[2]);
	MEM_Free((void *) args.load_addr);
}

EP3_INTERNAL void test_FS_Find_Component(void) {
	char out_path_a[FS_COMPONENT_PATH_MAX] = { ASCII_NULL };
	WCHAR out_path_w[FS_COMPONENT_PATH_MAX] = { UNICODE_NULL };

	ASSERT_EQ_INT(STATUS_FS_FAIL_ARGS_NULL, FS_Find_Component(EP3_ELF_DEF_NAME, NULL));
	ASSERT_EQ_INT(UNICODE_NULL, out_path_w[0]);
	ASSERT_EQ_INT(STATUS_FS_FAIL_ARGS_EMPTY, FS_Find_Component(NULL, out_path_w));
	ASSERT_EQ_INT(UNICODE_NULL, out_path_w[0]);
	ASSERT_EQ_INT(STATUS_FS_FAIL_ARGS_EMPTY, FS_Find_Component("", out_path_w));
	ASSERT_EQ_INT(UNICODE_NULL, out_path_w[0]);
	ASSERT_EQ_INT(STATUS_FS_FAIL_FILE_NOT_FOUND, FS_Find_Component("not_found.def", out_path_w));
	ASSERT_EQ_INT(UNICODE_NULL, out_path_w[0]);

	ASSERT_EQ_INT(STATUS_FS_OK, FS_Find_Component(EP3_ELF_DEF_NAME, out_path_w));
	ASSERT_EQ_INT(L'e', out_path_w[0]);
	PORTABLE_u_utoa(out_path_w, out_path_a);
	ASSERT_EQ_STR("ep3.def", out_path_a);
}

EP3_INTERNAL void test_P2K_EP3_File_System(void) {
	RUN_TEST(test_FS_Check_Open_File);
	RUN_TEST(test_FS_Load_Binary_File);
	RUN_TEST(test_FS_Load_Text_File);

	RUN_TEST(test_FS_Find_Component);
}

int main(void) {
	test_P2K_EP3_File_System();
	return RESULT_OK;
}
