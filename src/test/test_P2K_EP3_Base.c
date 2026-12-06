#include <P2K_SDK_Base.h>

#include <P2K_EP3_Base.h>

#include <P2K_EP3_Test.h>

EP3_INTERNAL void test_EP3_Base_Global_Register(void) {
	const EP3_BASE_GLOBAL_T ep3 = { 0 };
	ASSERT_EQ_INT(STATUS_BASE_OK, EP3_Base_Global_Register(&ep3));
}

EP3_INTERNAL void test_EP3_Base_Global(void) {
	ASSERT_NOT_NULL(EP3_Base_Global());
}

EP3_INTERNAL void test_P2K_EP3_Base(void) {
	RUN_TEST(test_EP3_Base_Global_Register);
	RUN_TEST(test_EP3_Base_Global);
}

int main(void) {
	test_P2K_EP3_Base();
	return RESULT_OK;
}
