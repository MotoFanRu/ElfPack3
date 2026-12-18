#include <P2K_SDK_Base.h>

#include <P2K_EP3_Test.h>

#include <P2K_EP3_Base.h>
#include <P2K_EP3_PFW_Version.h>

EP3_INTERNAL void test_EP3_API_Get_Phone(void) {
	ASSERT_EQ_STR("C330", EP3_API_Get_Phone());
}

EP3_INTERNAL void test_EP3_API_Get_Firmware(void) {
	ASSERT_EQ_STR("TA02_G_06.03.25R", EP3_API_Get_Firmware());
}

EP3_INTERNAL void test_EP3_API_Get_Version(void) {
	ASSERT_EQ_STR("v1.0 10-Nov-2025", EP3_API_Get_Version());
}

EP3_INTERNAL void test_P2K_EP3_PFW_Version(void) {
	RUN_TEST(test_EP3_API_Get_Phone);
	RUN_TEST(test_EP3_API_Get_Firmware);
	RUN_TEST(test_EP3_API_Get_Version);
}

int main(void) {
	test_P2K_EP3_PFW_Version();
	return RESULT_OK;
}
