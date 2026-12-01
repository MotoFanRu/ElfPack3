#include <P2K_SDK_Base.h>
#include <P2K_UIS_Ustring.h>
#include <P2K_UIS_Ustring_Portable.h>

#include <P2K_Assert.h>

#include <P2K_EP3_Base.h>
#include <P2K_EP3_Component.h>

EP3_INTERNAL void test_CMP_Find_Component(void) {
	char out_path_a[CMP_COMPONENT_PATH_MAX] = { ASCII_NULL };
	WCHAR out_path_w[CMP_COMPONENT_PATH_MAX] = { UNICODE_NULL};

	ASSERT_EQ_INT(RESULT_CMP_FAIL_NULL_ARG, CMP_Find_Component(EP3_ELF_DEF_NAME, NULL));
	ASSERT_EQ_INT(UNICODE_NULL, out_path_w[0]);
	ASSERT_EQ_INT(RESULT_CMP_FAIL_EMPTY_STRING, CMP_Find_Component(NULL, out_path_w));
	ASSERT_EQ_INT(UNICODE_NULL, out_path_w[0]);
	ASSERT_EQ_INT(RESULT_CMP_FAIL_EMPTY_STRING, CMP_Find_Component("", out_path_w));
	ASSERT_EQ_INT(UNICODE_NULL, out_path_w[0]);
	ASSERT_EQ_INT(RESULT_CMP_FAIL_FILE_NOT_FOUND, CMP_Find_Component("tst.def", out_path_w));
	ASSERT_EQ_INT(UNICODE_NULL, out_path_w[0]);

	ASSERT_EQ_INT(RESULT_CMP_OK, CMP_Find_Component(EP3_ELF_DEF_NAME, out_path_w));
	ASSERT_EQ_INT(L'e', out_path_w[0]);
	PORTABLE_u_utoa(out_path_w, out_path_a);
	ASSERT_EQ_STR("ep3.def", out_path_a);
}

EP3_INTERNAL void test_P2K_EP3_Component(void) {
	RUN_TEST(test_CMP_Find_Component);
}

int main(void) {
	test_P2K_EP3_Component();
	return RESULT_OK;
}
