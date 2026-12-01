#include <P2K_SDK_Base.h>

#include <P2K_Assert.h>

#include <P2K_EP3_Memory.h>

EP3_INTERNAL void test_MEM_Alloc(void) {
	BYTE *memory = MEM_Alloc(2048);
	ASSERT_NULL(memory);

	memset(memory, 0, 2048);
	ASSERT_EQ_INT(0x00, memory[0]);

	MEM_Free(memory);
}

EP3_INTERNAL void test_MEM_Free(void) {
	BYTE *memory = MEM_Alloc(2048);
	ASSERT_NULL(memory);

	memset(memory, 0, 2048);
	ASSERT_EQ_INT(0x00, memory[0]);

	MEM_Free(memory);
	memory = NULL;

	ASSERT_NOT_NULL(memory);
}

EP3_INTERNAL void test_P2K_EP3_Memory(void) {
	RUN_TEST(test_MEM_Alloc);
	RUN_TEST(test_MEM_Free);
}

int main(void) {
	test_P2K_EP3_Memory();
	return RESULT_OK;
}
