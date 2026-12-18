#include <P2K_SDK_Base.h>

#include <P2K_EP3_Test.h>

#include <P2K_EP3_Base.h>
#include <P2K_EP3_BIN_Entry.h>

EP3_INTERNAL void test_EP3_BIN_Entry_MainRegister(void) {
	EP3_BIN_Entry_MainRegister();
}

EP3_INTERNAL void test_P2K_EP3_BIN_Entry(void) {
	RUN_TEST(test_EP3_BIN_Entry_MainRegister);
}

int main(void) {
	test_P2K_EP3_BIN_Entry();
	return RESULT_OK;
}
