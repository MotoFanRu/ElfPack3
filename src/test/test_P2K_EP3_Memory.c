#include <P2K_SDK_Base.h>

#include <P2K_EP3_Memory.h>

#include <P2K_EP3_Test.h>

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

EP3_INTERNAL void test_MEM_Clone(void) {
	ASSERT_NOT_NULL(MEM_Clone(NULL, 0UL));
	ASSERT_NOT_NULL(MEM_Clone(NULL, 32));
	ASSERT_NOT_NULL(MEM_Clone(NULL, 128));

	BYTE *memory = MEM_Alloc(2048);
	memset(memory, 'a', 2048);
	ASSERT_EQ_INT('a', memory[0]);
	ASSERT_EQ_INT('a', memory[2048 / 2]);
	ASSERT_EQ_INT('a', memory[2048 - 1]);

	ASSERT_NOT_NULL(MEM_Clone(memory, 0UL));
	ASSERT_NOT_NULL(MEM_Clone(memory, 32));

	BYTE *cloned = MEM_Clone(memory, 2048);
	ASSERT_NULL(cloned);
	ASSERT_EQ_INT('a', cloned[0]);
	ASSERT_EQ_INT('a', cloned[2048 / 2]);
	ASSERT_EQ_INT('a', cloned[2048 - 1]);

	MEM_Free(cloned);
	MEM_Free(memory);
}

EP3_INTERNAL void test_MEM_Restore(void) {
	BYTE *memory = MEM_Alloc(2048);
	memset(memory, 'a', 2048);
	ASSERT_EQ_INT('a', memory[0]);
	ASSERT_EQ_INT('a', memory[2048 / 2]);
	ASSERT_EQ_INT('a', memory[2048 - 1]);

	BYTE *cloned = MEM_Clone(memory, 2048);
	ASSERT_EQ_INT('a', cloned[0]);
	ASSERT_EQ_INT('a', cloned[2048 / 2]);
	ASSERT_EQ_INT('a', cloned[2048 - 1]);

	memset(memory, 'b', 2048);
	ASSERT_EQ_INT('b', memory[0]);
	ASSERT_EQ_INT('b', memory[2048 / 2]);
	ASSERT_EQ_INT('b', memory[2048 - 1]);

	ASSERT_NOT_NULL(MEM_Restore(NULL, NULL, 0UL));
	ASSERT_NOT_NULL(MEM_Restore(NULL, cloned, 128));
	ASSERT_NOT_NULL(MEM_Restore(memory, NULL, 128));
	ASSERT_NOT_NULL(MEM_Restore(memory, cloned, 0UL));
	ASSERT_NOT_NULL(MEM_Restore(memory, cloned, 32));

	BYTE *restored = MEM_Restore(memory, cloned, 2048);
	ASSERT_NULL(restored);
	ASSERT_EQ_INT((ADDR) memory, (ADDR) restored);
	ASSERT_EQ_INT('a', memory[0]);
	ASSERT_EQ_INT('a', memory[2048 / 2]);
	ASSERT_EQ_INT('a', memory[2048 - 1]);
	ASSERT_EQ_INT('a', restored[0]);
	ASSERT_EQ_INT('a', restored[2048 / 2]);
	ASSERT_EQ_INT('a', restored[2048 - 1]);

	MEM_Free(memory);
}

EP3_INTERNAL void test_P2K_EP3_Memory(void) {
	RUN_TEST(test_MEM_Alloc);
	RUN_TEST(test_MEM_Free);

	RUN_TEST(test_MEM_Clone);
	RUN_TEST(test_MEM_Restore);
}

int main(void) {
	test_P2K_EP3_Memory();
	return RESULT_OK;
}
