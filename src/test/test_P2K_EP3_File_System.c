#include <P2K_SDK_Base.h>
#include <P2K_DL_File_System.h>
#include <P2K_UIS_Ustring_Portable.h>

#include <P2K_Logger.h>

#include <P2K_EP3_Test.h>

#include <P2K_EP3_Base.h>
#include <P2K_EP3_Args.h>
#include <P2K_EP3_Memory.h>
#include <P2K_EP3_File_System.h>

EP3_INTERNAL void test_FS_Split_File_Path(void) {
	WCHAR fname[BSG_MAX_FILE_NAME_LENGTH];
	WCHAR dpath[BSG_MAX_DIR_PATH_LENGTH];
	char fname_a[BSG_MAX_FILE_NAME_LENGTH];
	char dpath_a[BSG_MAX_DIR_PATH_LENGTH];

	ASSERT_EQ_INT(STATUS_FST_FAIL_ARGS_NULL, FS_Split_File_Path(NULL, NULL, L"/a/elf/ep3/some.elf"));
	ASSERT_EQ_INT(STATUS_FST_FAIL_ARGS_NULL, FS_Split_File_Path(NULL, dpath, L"/a/elf/ep3/some.elf"));
	ASSERT_EQ_INT(STATUS_FST_FAIL_ARGS_NULL, FS_Split_File_Path(fname, NULL, L"/a/elf/ep3/some.elf"));

	fname[0] = L'X';
	dpath[0] = L'Y';
	ASSERT_EQ_INT(STATUS_FST_FAIL_ARGS_EMPTY, FS_Split_File_Path(fname, dpath, NULL));
	ASSERT_EQ_INT(UNICODE_NULL, fname[0]);
	ASSERT_EQ_INT(UNICODE_NULL, dpath[0]);
	fname[0] = L'X';
	dpath[0] = L'Y';
	ASSERT_EQ_INT(STATUS_FST_FAIL_ARGS_EMPTY, FS_Split_File_Path(fname, dpath, L""));
	ASSERT_EQ_INT(UNICODE_NULL, fname[0]);
	ASSERT_EQ_INT(UNICODE_NULL, dpath[0]);

	WCHAR long_fpath[BSG_MAX_FILE_PATH_LENGTH + 4];
	for (INT32 i = 0; i < BSG_MAX_FILE_PATH_LENGTH; ++i) { long_fpath[i] = L'A'; }
	long_fpath[BSG_MAX_FILE_PATH_LENGTH] = UNICODE_NULL;
	ASSERT_EQ_INT(STATUS_FST_FAIL_FILE_PATH_LENGTH, FS_Split_File_Path(fname, dpath, long_fpath));
	ASSERT_EQ_INT(UNICODE_NULL, fname[0]);
	ASSERT_EQ_INT(UNICODE_NULL, dpath[0]);

	WCHAR long_fname[BSG_MAX_FILE_NAME_LENGTH + 4];
	long_fname[0] = L'/';
	for (INT32 i = 1; i <= BSG_MAX_FILE_NAME_LENGTH; ++i) {
		long_fname[i] = L'b';
	}
	long_fname[BSG_MAX_FILE_NAME_LENGTH + 1] = UNICODE_NULL;
	ASSERT_EQ_INT(STATUS_FST_FAIL_FILE_NAME_LENGTH, FS_Split_File_Path(fname, dpath, long_fname));
	ASSERT_EQ_INT(UNICODE_NULL, fname[0]);
	ASSERT_EQ_INT(UNICODE_NULL, dpath[0]);

	WCHAR long_dpath[BSG_MAX_DIR_PATH_LENGTH + 8];
	for (INT32 i = 0; i < BSG_MAX_DIR_PATH_LENGTH; ++i) {
		long_dpath[i] = L'c';
	}
	long_dpath[BSG_MAX_DIR_PATH_LENGTH] = L'/';
	long_dpath[BSG_MAX_DIR_PATH_LENGTH + 1] = L'f';
	long_dpath[BSG_MAX_DIR_PATH_LENGTH + 2] = UNICODE_NULL;
	ASSERT_EQ_INT(STATUS_FST_FAIL_DIR_PATH_LENGTH, FS_Split_File_Path(fname, dpath, long_dpath));
	ASSERT_EQ_INT(UNICODE_NULL, fname[0]);
	ASSERT_EQ_INT(UNICODE_NULL, dpath[0]);

	ASSERT_EQ_INT(STATUS_FST_OK, FS_Split_File_Path(fname, dpath, L"/a/elf/ep3/some.elf"));
	PORTABLE_u_utoa(fname, fname_a);
	PORTABLE_u_utoa(dpath, dpath_a);
	ASSERT_EQ_STR("some.elf", fname_a);
	ASSERT_EQ_STR("/a/elf/ep3", dpath_a);

	ASSERT_EQ_INT(STATUS_FST_OK, FS_Split_File_Path(fname, dpath, L"/some.elf"));
	PORTABLE_u_utoa(fname, fname_a);
	PORTABLE_u_utoa(dpath, dpath_a);
	ASSERT_EQ_STR("some.elf", fname_a);
	ASSERT_EQ_STR("/", dpath_a);

	ASSERT_EQ_INT(STATUS_FST_OK, FS_Split_File_Path(fname, dpath, L"some.elf"));
	PORTABLE_u_utoa(fname, fname_a);
	PORTABLE_u_utoa(dpath, dpath_a);
	ASSERT_EQ_STR("some.elf", fname_a);
	ASSERT_EQ_STR("", dpath_a);

	ASSERT_EQ_INT(STATUS_FST_OK, FS_Split_File_Path(fname, dpath, L"/a/elf/ep3/"));
	PORTABLE_u_utoa(fname, fname_a);
	PORTABLE_u_utoa(dpath, dpath_a);
	ASSERT_EQ_STR("", fname_a);
	ASSERT_EQ_STR("/a/elf/ep3", dpath_a);
}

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
	SIZE_T max_size = 0x1000; /* 4 KB */
	SIZE_T min_size = FS_FILE_SIZE_TOO_SMALL;
	DL_FS_SIZE_T size;
	DL_FS_HANDLE_T handle_1;
	DL_FS_HANDLE_T handle_2;

	ASSERT_EQ_INT(
		STATUS_FST_FAIL_ARGS_NULL, FS_Check_Open_File(NULL, &size, min_size, max_size, DL_FS_READ_MODE, L"ep3.def")
	);
	ASSERT_EQ_INT(
		STATUS_FST_FAIL_ARGS_NULL, FS_Check_Open_File(&handle_1, NULL, min_size, max_size, DL_FS_READ_MODE, L"ep3.def")
	);
	ASSERT_EQ_INT(
		STATUS_FST_FAIL_FILE_PATH_LENGTH, FS_Check_Open_File(
			&handle_1, &size, min_size, max_size, DL_FS_READ_MODE, NULL
		)
	);
	ASSERT_EQ_INT(
		STATUS_FST_FAIL_FILE_PATH_LENGTH, FS_Check_Open_File(
			&handle_1, &size, min_size, max_size, DL_FS_READ_MODE, L""
		)
	);

	ASSERT_EQ_INT(
		STATUS_FST_FAIL_FILE_TOO_SMALL_OR_NOT_EXIST,
		FS_Check_Open_File(&handle_1, &size, min_size, max_size, DL_FS_READ_MODE, L"not_found.cfg"
	));
	ASSERT_EQ_INT(
		STATUS_FST_FAIL_FILE_TOO_SMALL_OR_NOT_EXIST,
		FS_Check_Open_File(&handle_1, &size, min_size, max_size, DL_FS_READ_MODE, L"ep3_small.cfg"
	));

	ASSERT_EQ_INT(STATUS_FST_OK, FS_Check_Open_File(
		&handle_1, &size, min_size, max_size, DL_FS_READ_MODE, L"ep3.def")
	);
	ASSERT_EQ_INT(1647, size);
	ASSERT_EQ_INT(0x0000, handle_1);

	max_size = 0x1000; /* 4 KB */
	ASSERT_EQ_INT(STATUS_FST_OK, FS_Check_Open_File(
		&handle_2, &size, min_size, max_size, DL_FS_READ_MODE, L"ep3_crlf.def")
	);
	ASSERT_EQ_INT(1706, size);
	ASSERT_EQ_INT(0x0001, handle_2);

	ASSERT_EQ_INT(DL_FS_RESULT_SUCCESS, DL_FsCloseFile(handle_1));
	ASSERT_EQ_INT(DL_FS_RESULT_SUCCESS, DL_FsCloseFile(handle_2));

	min_size = 2; /* 2 B */
	max_size = 0x1000; /* 4 KB */
	ASSERT_EQ_INT(STATUS_FST_OK, FS_Check_Open_File(
		&handle_1, &size, min_size, max_size, DL_FS_READ_MODE, L"ep3_small.cfg")
	);
	ASSERT_EQ_INT(2, size);
	ASSERT_EQ_INT(0x0000, handle_1);
	ASSERT_EQ_INT(DL_FS_RESULT_SUCCESS, DL_FsCloseFile(handle_1));

	min_size = 2; /* 2 B */
	max_size = 0x1000; /* 4 KB */
	ASSERT_EQ_INT(
		STATUS_FST_FAIL_FILE_TOO_SMALL_OR_NOT_EXIST,
		FS_Check_Open_File(&handle_1, &size, min_size, max_size, DL_FS_WRITE_MODE, L"test_3.bin")
	);

	min_size = 0;
	max_size = 0;
	ASSERT_EQ_INT(STATUS_FST_OK, FS_Check_Open_File(
		&handle_1, &size, min_size, max_size, DL_FS_WRITE_MODE, L"test_3.bin")
	);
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

	memcpy(args.fpath, L"", sizeof(WCHAR) * 1);
	args.load_mode = LOAD_MODE_ALLOC;
	ASSERT_EQ_INT(STATUS_FST_FAIL_ARGS_EMPTY, FS_Load_Binary_File(&args));

	memcpy(args.fpath, L"ep3.def", sizeof(WCHAR) * 8);
	args.load_mode = LOAD_MODE_NONE;
	ASSERT_EQ_INT(STATUS_FST_FAIL_ARGS_WRONG, FS_Load_Binary_File(&args));

	memcpy(args.fpath, L"ep3.def", sizeof(WCHAR) * 8);
	args.load_mode = LOAD_MODE_CLONE;
	ASSERT_EQ_INT(STATUS_FST_FAIL_ARGS_WRONG, FS_Load_Binary_File(&args));

	memcpy(args.fpath, L"ep3.def", sizeof(WCHAR) * 8);
	args.load_mode = (LOAD_MODE_T) 5;
	ASSERT_EQ_INT(STATUS_FST_FAIL_ARGS_WRONG, FS_Load_Binary_File(&args));

	memcpy(args.fpath, L"ep3.def", sizeof(WCHAR) * 8);
	args.load_mode = LOAD_MODE_NONE;
	args.load_addr = (ADDR) 0x10000002;
	ASSERT_EQ_INT(STATUS_FST_FAIL_ADDR_UNALIGNED, FS_Load_Binary_File(&args));

	memcpy(args.fpath, L"ep3.def", sizeof(WCHAR) * 8);
	args.load_mode = LOAD_MODE_CLONE;
	args.load_addr = (ADDR) 0x10000002;
	ASSERT_EQ_INT(STATUS_FST_FAIL_ADDR_UNALIGNED, FS_Load_Binary_File(&args));

	__attribute__((aligned(4)))
	BYTE buffer[4096];

	memcpy(args.fpath, L"ep3.def", sizeof(WCHAR) * 8);
	args.load_mode = LOAD_MODE_NONE;
	args.load_addr = (ADDR) buffer;
	ASSERT_EQ_INT(STATUS_FST_OK, FS_Load_Binary_File(&args));
	L("[EP3 FST I T]: load_addr=" PRI_ADDR "\n", (ADDR) args.load_addr);
	L("[EP3 FST I T]: save_addr=" PRI_ADDR "\n", (ADDR) args.save_addr);
	L("[EP3 FST I T]: load_size=%d\n", args.load_size);
	ASSERT_EQ_INT('A', ((BYTE *) args.load_addr)[2]);
	memset(buffer, 0, 4096);

	memcpy(args.fpath, L"ep3.def", sizeof(WCHAR) * 8);
	args.load_mode = LOAD_MODE_ALLOC;
	args.load_addr = NULL_ADDR;
	ASSERT_EQ_INT(STATUS_FST_OK, FS_Load_Binary_File(&args));
	L("[EP3 FST I T]: load_addr=" PRI_ADDR "\n", (ADDR) args.load_addr);
	L("[EP3 FST I T]: save_addr=" PRI_ADDR "\n", (ADDR) args.save_addr);
	L("[EP3 FST I T]: load_size=%d\n", args.load_size);
	ASSERT_EQ_INT('A', ((BYTE *) args.load_addr)[2]);
	MEM_Free((void *) args.load_addr);

	memcpy(args.fpath, L"ep3.def", sizeof(WCHAR) * 8);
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

	memcpy(args.fpath, L"", sizeof(WCHAR) * 1);
	args.load_mode = LOAD_MODE_ALLOC;
	ASSERT_EQ_INT(STATUS_FST_FAIL_ARGS_EMPTY, FS_Load_Text_File(&args));

	memcpy(args.fpath, L"ep3.def", sizeof(WCHAR) * 8);
	args.load_mode = LOAD_MODE_NONE;
	ASSERT_EQ_INT(STATUS_FST_FAIL_ARGS_WRONG, FS_Load_Text_File(&args));

	memcpy(args.fpath, L"ep3.def", sizeof(WCHAR) * 8);
	args.load_mode = LOAD_MODE_CLONE;
	ASSERT_EQ_INT(STATUS_FST_FAIL_ARGS_WRONG, FS_Load_Text_File(&args));

	memcpy(args.fpath, L"ep3.def", sizeof(WCHAR) * 8);
	args.load_mode = (LOAD_MODE_T) 5;
	ASSERT_EQ_INT(STATUS_FST_FAIL_ARGS_WRONG, FS_Load_Text_File(&args));

	memcpy(args.fpath, L"ep3.def", sizeof(WCHAR) * 8);
	args.load_mode = LOAD_MODE_ALLOC;
	ASSERT_EQ_INT(STATUS_FST_OK, FS_Load_Text_File(&args));
	L("[EP3 FST I T]: load_addr=" PRI_ADDR "\n", (ADDR) args.load_addr);
	L("[EP3 FST I T]: load_size=%d\n", args.load_size);
	ASSERT_EQ_INT('A', ((BYTE *) args.load_addr)[2]);
	MEM_Free((void *) args.load_addr);

	memcpy(args.fpath, L"ep3_no_lf.def", sizeof(WCHAR) * 14);
	args.load_mode = LOAD_MODE_ALLOC;
	ASSERT_EQ_INT(STATUS_FST_OK, FS_Load_Text_File(&args));
	L("[EP3 FST I T]: load_addr=" PRI_ADDR "\n", (ADDR) args.load_addr);
	L("[EP3 FST I T]: load_size=%d\n", args.load_size);
	ASSERT_EQ_INT('A', ((BYTE *) args.load_addr)[2]);
	MEM_Free((void *) args.load_addr);
}

EP3_INTERNAL void test_FS_Load_Free(void) {
	LOAD_ARGS_T args = { 0 };

	ASSERT_EQ_INT(STATUS_FST_FAIL_ARGS_NULL, FS_Load_Free(NULL));

	args.load_mode = LOAD_MODE_NONE;
	ASSERT_EQ_INT(STATUS_FST_OK, FS_Load_Free(&args));

	args.load_mode = LOAD_MODE_ALLOC;
	ASSERT_EQ_INT(STATUS_FST_FAIL_ARGS_WRONG, FS_Load_Free(&args));

	args.load_mode = LOAD_MODE_CLONE;
	args.load_addr = (ADDR) malloc(4096);
	ASSERT_EQ_INT(STATUS_FST_FAIL_ARGS_WRONG, FS_Load_Free(&args));
	free((void *) args.load_addr);

	args.load_mode = LOAD_MODE_ALLOC;
	args.load_size = 4096;
	args.load_addr = (ADDR) malloc(4096);
	ASSERT_EQ_INT(LOAD_MODE_ALLOC, args.load_mode);
	ASSERT_EQ_INT(4096, args.load_size);
	ASSERT_NOT_NULL((ADDR *) args.load_addr);
	ASSERT_EQ_INT(STATUS_FST_OK, FS_Load_Free(&args));
	ASSERT_EQ_INT(0, args.load_size);
	ASSERT_NULL((ADDR *) args.load_addr);

	args.load_mode = LOAD_MODE_CLONE;
	args.load_size = 4096;
	args.load_addr = (ADDR) malloc(4096);
	memset((void *) args.load_addr, 'A', 4096);
	args.save_addr = (ADDR) malloc(4096);
	memset((void *) args.save_addr, 'B', 4096);
	ASSERT_EQ_INT(LOAD_MODE_CLONE, args.load_mode);
	ASSERT_EQ_INT(4096, args.load_size);
	ASSERT_NOT_NULL((ADDR *) args.load_addr);
	ASSERT_NOT_NULL((ADDR *) args.save_addr);
	ASSERT_EQ_INT(STATUS_FST_OK, FS_Load_Free(&args));
	ASSERT_EQ_INT(0, args.load_size);
	ASSERT_NOT_NULL((ADDR *) args.load_addr);
	ASSERT_EQ_INT('B', ((BYTE *) args.load_addr)[0]);
	free((void *) args.load_addr);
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
	memcpy(args.fpath, L"test.data", sizeof(WCHAR) * 10);
	args.load_mode = LOAD_MODE_NONE;
	args.load_addr = (ADDR) buffer;
	ASSERT_EQ_INT(STATUS_FST_OK, FS_Load_Binary_File(&args));
	ASSERT_EQ_INT('D', ((BYTE *) args.load_addr)[0]);
	ASSERT_EQ_INT('D', ((BYTE *) args.load_addr)[4096 / 2]);
	ASSERT_EQ_INT('D', ((BYTE *) args.load_addr)[4096 - 1]);

	ASSERT_EQ_INT(DL_FS_RESULT_SUCCESS, DL_FsDeleteFile(L"test.data", DL_FS_OWNER_RESERVED));
}

EP3_INTERNAL void test_FS_Find_Resolver(void) {
	WCHAR found_path[BSG_MAX_FILE_PATH_LENGTH] = { 0 };

	const WCHAR *paths_1[] = {
		L"",
		L"/a/ep3",
		L"/a/elf"
	};

	const WCHAR *paths_2[] = {
		L"/b/elf",
		L"/a/mobile/elf",
		L"/a/elf"
	};

	ASSERT_EQ_INT(STATUS_FST_FAIL_ARGS_NULL, FS_Find_Resolver(NULL, NULL, NULL, 0));
	ASSERT_EQ_INT(UNICODE_NULL, found_path[0]);
	ASSERT_EQ_INT(STATUS_FST_FAIL_ARGS_EMPTY, FS_Find_Resolver(found_path, NULL, NULL, 0));
	ASSERT_EQ_INT(UNICODE_NULL, found_path[0]);
	ASSERT_EQ_INT(STATUS_FST_FAIL_ARGS_EMPTY, FS_Find_Resolver(found_path, L"", NULL, 0));
	ASSERT_EQ_INT(UNICODE_NULL, found_path[0]);
	ASSERT_EQ_INT(STATUS_FST_FAIL_ARGS_NULL, FS_Find_Resolver(found_path, L"ep3.def", NULL, 0));
	ASSERT_EQ_INT(UNICODE_NULL, found_path[0]);
	ASSERT_EQ_INT(STATUS_FST_FAIL_ARGS_WRONG, FS_Find_Resolver(found_path, L"ep3.def", paths_1, 0));
	ASSERT_EQ_INT(UNICODE_NULL, found_path[0]);

	ASSERT_EQ_INT(STATUS_FST_FAIL_FILE_NOT_FOUND, FS_Find_Resolver(found_path, L"ep3.def", paths_2, 1));
	ASSERT_EQ_INT(UNICODE_NULL, found_path[0]);
	ASSERT_EQ_INT(STATUS_FST_FAIL_FILE_NOT_FOUND, FS_Find_Resolver(found_path, L"ep3.def", paths_2, 2));
	ASSERT_EQ_INT(UNICODE_NULL, found_path[0]);
	ASSERT_EQ_INT(STATUS_FST_FAIL_FILE_NOT_FOUND, FS_Find_Resolver(found_path, L"ep3.def", paths_2, 3));
	ASSERT_EQ_INT(UNICODE_NULL, found_path[0]);

	ASSERT_EQ_INT(STATUS_FST_OK, FS_Find_Resolver(found_path, L"ep3.def", paths_1, 1));
	ASSERT_EQ_INT(L'e', found_path[0]);
	ASSERT_EQ_INT(STATUS_FST_OK, FS_Find_Resolver(found_path, L"ep3.def", paths_1, 2));
	ASSERT_EQ_INT(L'e', found_path[0]);
	ASSERT_EQ_INT(STATUS_FST_OK, FS_Find_Resolver(found_path, L"ep3.def", paths_1, 3));
	ASSERT_EQ_INT(L'e', found_path[0]);
}

EP3_INTERNAL void test_FS_Find_Component(void) {
	char out_path_a[BSG_MAX_FILE_PATH_LENGTH] = { ASCII_NULL };
	LOAD_ARGS_T args = { 0 };

	ASSERT_EQ_INT(STATUS_FST_FAIL_ARGS_NULL, FS_Find_Component(NULL, EP3_ELF_DEF_NAME));
	ASSERT_EQ_INT(UNICODE_NULL, args.fpath[0]);
	ASSERT_EQ_INT(STATUS_FST_FAIL_ARGS_EMPTY, FS_Find_Component(&args, NULL));
	ASSERT_EQ_INT(UNICODE_NULL, args.fpath[0]);
	ASSERT_EQ_INT(STATUS_FST_FAIL_ARGS_EMPTY, FS_Find_Component(&args, ""));
	ASSERT_EQ_INT(UNICODE_NULL, args.fpath[0]);
	ASSERT_EQ_INT(STATUS_FST_FAIL_FILE_TOO_SMALL_OR_NOT_EXIST, FS_Find_Component(&args, "not_found.def"));
	ASSERT_EQ_INT(UNICODE_NULL, args.fpath[0]);

	ASSERT_EQ_INT(STATUS_FST_OK, FS_Find_Component(&args, EP3_ELF_DEF_NAME));
	ASSERT_EQ_INT(L'e', args.fpath[0]);
	PORTABLE_u_utoa(args.fpath, out_path_a);
	ASSERT_EQ_STR("ep3.def", out_path_a);
}

EP3_INTERNAL void test_P2K_EP3_File_System(void) {
	RUN_TEST(test_FS_Split_File_Path);
	RUN_TEST(test_FS_Check_Open_File);

	RUN_TEST(test_FS_Check_Path_Length);
	RUN_TEST(test_FS_Load_Binary_File);
	RUN_TEST(test_FS_Load_Text_File);
	RUN_TEST(test_FS_Load_Free);
	RUN_TEST(test_FS_Save_File);

	RUN_TEST(test_FS_Find_Resolver);
	RUN_TEST(test_FS_Find_Component);
}

int main(void) {
	test_P2K_EP3_File_System();
	return RESULT_OK;
}
