#include <P2K_SDK_Base.h>

#include <P2K_EP3_Test.h>

#include <P2K_EP3_Base.h>
#include <P2K_EP3_Args.h>
#include <P2K_EP3_Memory.h>
#include <P2K_EP3_BIN_Loader.h>

EP3_INTERNAL void test_BIN_LDR_Jump_To(void) {
	EXEC_ARGS_T args = { 0 };

	ASSERT_EQ_INT(STATUS_EP3_OK, BIN_LDR_Jump_To(&args));

	memcpy(args.largs.fpath, L"hello.bin", sizeof(WCHAR) * 10);
	ASSERT_EQ_INT(STATUS_EP3_OK, BIN_LDR_Jump_To(&args));
}

EP3_INTERNAL void test_EP3_API_BIN_Jump(void) {
	LOAD_ARGS_T args = { 0 };

	ASSERT_EQ_INT(STATUS_BIN_FAIL_ARGS_NULL, EP3_API_BIN_Jump(NULL));

	ASSERT_EQ_INT(STATUS_FST_FAIL_ARGS_EMPTY, EP3_API_BIN_Jump(&args));

	__attribute__((aligned(4)))
	BYTE buffer[4096];

	memcpy(args.fpath, L"hello.bin", sizeof(WCHAR) * 10);
	args.load_addr = (ADDR) buffer;
	args.load_mode = LOAD_MODE_NONE;
	ASSERT_EQ_INT(STATUS_BIN_OK, EP3_API_BIN_Jump(&args));

	memcpy(args.fpath, L"hello.bin", sizeof(WCHAR) * 10);
	args.load_addr = NULL_ADDR;
	args.load_mode = LOAD_MODE_ALLOC;
	ASSERT_EQ_INT(STATUS_BIN_OK, EP3_API_BIN_Jump(&args));
	ASSERT_EQ_INT('l', ((BYTE *) args.load_addr)[2]);
	MEM_Free((void *) args.load_addr);

	memset(buffer, 'Z', 4096);
	memcpy(args.fpath, L"hello.bin", sizeof(WCHAR) * 10);
	args.load_addr = (ADDR) buffer;
	args.load_mode = LOAD_MODE_CLONE;
	ASSERT_EQ_INT(STATUS_BIN_OK, EP3_API_BIN_Jump(&args));
	ASSERT_EQ_INT('l', ((BYTE *) args.load_addr)[2]);
	ASSERT_EQ_INT('Z', ((BYTE *) args.save_addr)[2]);
	MEM_Restore((void *) args.load_addr, (void *) args.save_addr, args.load_size);
	ASSERT_EQ_INT('Z', ((BYTE *) args.load_addr)[2]);
}

EP3_INTERNAL void test_EP3_API_BIN_Load(void) {
	LOAD_ARGS_T args = { 0 };

	ASSERT_EQ_INT(STATUS_BIN_FAIL_ARGS_NULL, EP3_API_BIN_Load(NULL));

	ASSERT_EQ_INT(STATUS_FST_FAIL_ARGS_EMPTY, EP3_API_BIN_Load(&args));

	__attribute__((aligned(4)))
	BYTE buffer[4096];

	memcpy(args.fpath, L"hello.bin", sizeof(WCHAR) * 10);
	args.load_addr = (ADDR) buffer;
	args.load_mode = LOAD_MODE_NONE;
	ASSERT_EQ_INT(STATUS_BIN_OK, EP3_API_BIN_Load(&args));

	ASSERT_NOT_NULL(BSG_Base_Global_Host(FALSE));

	args.register_it = TRUE;
	ASSERT_EQ_INT(STATUS_BIN_OK, EP3_API_BIN_Load(&args));

	ASSERT_NULL(BSG_Base_Global_Host(TRUE));
}

EP3_INTERNAL void test_EP3_API_BIN_Free(void) {
	LOAD_ARGS_T args = { 0 };

	ASSERT_EQ_INT(STATUS_BIN_FAIL_ARGS_NULL, EP3_API_BIN_Free(NULL));

	memcpy(args.fpath, L"hello.bin", sizeof(WCHAR) * 10);
	args.load_addr = NULL_ADDR;
	args.load_mode = LOAD_MODE_ALLOC;
	ASSERT_EQ_INT(STATUS_BIN_OK, EP3_API_BIN_Load(&args));
	ASSERT_EQ_INT('l', ((BYTE *) args.load_addr)[2]);

	ASSERT_EQ_INT(STATUS_BIN_OK, EP3_API_BIN_Free(&args));

	__attribute__((aligned(4)))
	BYTE buffer[4096];
	memset(buffer, 'Z', 4096);
	memcpy(args.fpath, L"hello.bin", sizeof(WCHAR) * 10);
	args.load_addr = (ADDR) buffer;
	args.load_mode = LOAD_MODE_CLONE;
	ASSERT_EQ_INT(STATUS_BIN_OK, EP3_API_BIN_Load(&args));
	ASSERT_EQ_INT('l', ((BYTE *) args.load_addr)[2]);
	ASSERT_EQ_INT('Z', ((BYTE *) args.save_addr)[2]);
	ASSERT_EQ_INT(STATUS_BIN_OK, EP3_API_BIN_Free(&args));
	ASSERT_EQ_INT('Z', ((BYTE *) args.load_addr)[2]);

	ASSERT_NOT_NULL(BSG_Base_Global_Host(FALSE));

	memset(buffer, 'Z', 4096);
	memcpy(args.fpath, L"hello.bin", sizeof(WCHAR) * 10);
	args.load_addr = (ADDR) buffer;
	args.load_mode = LOAD_MODE_CLONE;
	args.register_it = TRUE;
	ASSERT_EQ_INT(STATUS_BIN_OK, EP3_API_BIN_Load(&args));
	ASSERT_EQ_INT('l', ((BYTE *) args.load_addr)[2]);
	ASSERT_EQ_INT('Z', ((BYTE *) args.save_addr)[2]);

	ASSERT_EQ_INT(STATUS_BIN_OK, EP3_API_BIN_Free(&args));
	ASSERT_EQ_INT('Z', ((BYTE *) args.load_addr)[2]);

	ASSERT_NULL(BSG_Base_Global_Host(TRUE));
}

EP3_INTERNAL void test_P2K_EP3_BIN_Loader(void) {
	RUN_TEST(test_BIN_LDR_Jump_To);

	RUN_TEST(test_EP3_API_BIN_Jump);
	RUN_TEST(test_EP3_API_BIN_Load);
	RUN_TEST(test_EP3_API_BIN_Free);
}

int main(void) {
	test_P2K_EP3_BIN_Loader();
	return RESULT_OK;
}
