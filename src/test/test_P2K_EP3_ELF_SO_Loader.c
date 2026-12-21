#include <P2K_SDK_Base.h>

#include <P2K_EP3_Test.h>

#include <P2K_EP3_Base.h>
#include <P2K_EP3_Memory.h>
#include <P2K_EP3_ELF_SO_Loader.h>

EP3_INTERNAL void test_ELF_ESO_Init(void) {
	ESO_TBL_T *eso = NULL;

	ASSERT_EQ_INT(STATUS_ESO_FAIL_ARGS_NULL, ELF_ESO_Init(NULL, 0));
	ASSERT_NULL(eso);

	ASSERT_EQ_INT(STATUS_ESO_FAIL_ARGS_WRONG, ELF_ESO_Init(&eso, 0));
	ASSERT_NULL(eso);

	ASSERT_EQ_INT(STATUS_ESO_OK, ELF_ESO_Init(&eso, 8));
	ASSERT_NOT_NULL(eso);
	ASSERT_NOT_NULL(eso->libs);
	ASSERT_EQ_INT(0, eso->cnt);
	ASSERT_EQ_INT(8, eso->max);
	MEM_Free(eso->libs);
	MEM_Free(eso);

	ASSERT_EQ_INT(STATUS_ESO_OK, ELF_ESO_Init(&eso, 32));
	ASSERT_NOT_NULL(eso);
	ASSERT_NOT_NULL(eso->libs);
	ASSERT_EQ_INT(0, eso->cnt);
	ASSERT_EQ_INT(32, eso->max);
	MEM_Free(eso->libs);
	MEM_Free(eso);
}

EP3_INTERNAL void test_P2K_EP3_ELF_SO_Loader(void) {
	RUN_TEST(test_ELF_ESO_Init);
}

int main(void) {
	test_P2K_EP3_ELF_SO_Loader();
	return RESULT_OK;
}
