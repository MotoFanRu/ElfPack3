#include <P2K_SDK_Base.h>

#include <P2K_EP3_Test.h>

#include <P2K_EP3_Memory.h>
#include <P2K_EP3_Base.h>

EP3_INTERNAL void test_BSG_Base_Global_Register(void) {
	const BASE_GLOBAL_T ep3 = { 0 };
	ASSERT_EQ_INT(STATUS_BSG_OK, BSG_Base_Global_Register(&ep3));
}

EP3_INTERNAL void test_BSG_Base_Global_Init(void) {
	BASE_GLOBAL_T *bsg = NULL;
	ASSERT_NULL(bsg);
	ASSERT_EQ_INT(STATUS_BSG_OK, BSG_Base_Global_Init(&bsg));
	ASSERT_NOT_NULL(bsg);
	MEM_Free(bsg);
}

EP3_INTERNAL void test_BSG_Base_Global(void) {
	ASSERT_NOT_NULL(BSG_Base_Global_Host(FALSE));

	ASSERT_NOT_NULL(BSG_Base_Global());

	ASSERT_NULL(BSG_Base_Global_Host(TRUE));
}

EP3_INTERNAL void test_P2K_EP3_Base(void) {
	RUN_TEST(test_BSG_Base_Global_Register);
	RUN_TEST(test_BSG_Base_Global_Init);
	RUN_TEST(test_BSG_Base_Global);
}

int main(void) {
	test_P2K_EP3_Base();
	return RESULT_OK;
}
