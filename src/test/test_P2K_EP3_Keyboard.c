#include <P2K_SDK_Base.h>

#include <P2K_EP3_Test.h>

#include <P2K_EP3_Base.h>
#include <P2K_EP3_Keyboard.h>

EP3_INTERNAL void test_KBD_IsZeroDisableKeyPressed(void) {
	ASSERT_FALSE(KBD_IsZeroDisableKeyPressed());
}

EP3_INTERNAL void test_P2K_EP3_Keyboard(void) {
	RUN_TEST(test_KBD_IsZeroDisableKeyPressed);
}

int main(void) {
	test_P2K_EP3_Keyboard();
	return RESULT_OK;
}
