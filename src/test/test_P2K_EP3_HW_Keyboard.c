#include <P2K_SDK_Base.h>

#include <P2K_Assert.h>

#include <P2K_EP3_HW_Keyboard.h>

EP3_INTERNAL void test_HWKB_IsZeroDisableKeyPressed(void) {
	ASSERT_FALSE(HWKB_IsZeroDisableKeyPressed());
}

EP3_INTERNAL void test_P2K_EP3_HW_Keyboard(void) {
	RUN_TEST(test_HWKB_IsZeroDisableKeyPressed);
}

int main(void) {
	test_P2K_EP3_HW_Keyboard();
	return RESULT_OK;
}
