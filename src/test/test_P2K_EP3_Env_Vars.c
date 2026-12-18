#include <P2K_SDK_Base.h>
#include <P2K_Hash_Portable.h>
#include <P2K_UIS_Ustring_Portable.h>

#include <P2K_EP3_Test.h>

#include <P2K_EP3_Base.h>
#include <P2K_EP3_Memory.h>
#include <P2K_EP3_Env_Vars.h>

EP3_INTERNAL void test_ENV_Vars_Init(void) {
	ENV_VAR_T *env = NULL;
	ASSERT_NULL(env);

	ASSERT_EQ_INT(STATUS_ENV_FAIL_ARGS_NULL, ENV_Vars_Init(NULL, 0));
	ASSERT_NULL(env);

	ASSERT_EQ_INT(STATUS_ENV_FAIL_ARGS_NULL, ENV_Vars_Init(NULL, 5));
	ASSERT_NULL(env);

	ASSERT_EQ_INT(STATUS_ENV_OK, ENV_Vars_Init(&env, 0));
	ASSERT_NULL(env);

	ASSERT_EQ_INT(STATUS_ENV_OK, ENV_Vars_Init(&env, 16));
	ASSERT_NOT_NULL(env);
	ASSERT_EQ_INT(env->max, 16);
	ASSERT_EQ_INT(env->cnt, 0);
	ASSERT_NOT_NULL(env->vars);
	ASSERT_EQ_INT(0, env->vars[0].hash);
	ASSERT_EQ_INT(L'\0', env->vars[0].var[0]);

	MEM_Free(env);
	MEM_Free(env->vars);
}

EP3_INTERNAL void test_ENV_Vars_Get_Idx(void) {
	ENV_VAR_T *env = NULL;

	ASSERT_EQ_INT(STATUS_ENV_OK, ENV_Vars_Init(&env, 5));

	ASSERT_EQ_INT(STATUS_ENV_OK, ENV_Vars_setenv(env, "SOME_VAR_1", L"Value 1"));
	ASSERT_EQ_INT(STATUS_ENV_OK, ENV_Vars_setenv(env, "SOME_VAR_2", L"Value 2"));
	ASSERT_EQ_INT(STATUS_ENV_OK, ENV_Vars_setenv(env, "SOME_VAR_3", L"Value 3"));
	ASSERT_EQ_INT(STATUS_ENV_OK, ENV_Vars_setenv(env, "SOME_VAR_4", L"Value 4"));
	ASSERT_EQ_INT(STATUS_ENV_OK, ENV_Vars_setenv(env, "SOME_VAR_5", L"Value 5"));

	ASSERT_EQ_INT(-1, ENV_Vars_Get_Idx(env, FNV1A32("SOME_VAR_0")));
	ASSERT_EQ_INT(0, ENV_Vars_Get_Idx(env, FNV1A32("SOME_VAR_1")));
	ASSERT_EQ_INT(1, ENV_Vars_Get_Idx(env, FNV1A32("SOME_VAR_2")));
	ASSERT_EQ_INT(2, ENV_Vars_Get_Idx(env, FNV1A32("SOME_VAR_3")));
	ASSERT_EQ_INT(3, ENV_Vars_Get_Idx(env, FNV1A32("SOME_VAR_4")));
	ASSERT_EQ_INT(4, ENV_Vars_Get_Idx(env, FNV1A32("SOME_VAR_5")));
	ASSERT_EQ_INT(-1, ENV_Vars_Get_Idx(env, FNV1A32("SOME_VAR_6")));

	MEM_Free(env);
	MEM_Free(env->vars);
}

EP3_INTERNAL void test_ENV_Vars_setenv(void) {
	ENV_VAR_T *env = NULL;

	ASSERT_EQ_INT(STATUS_ENV_OK, ENV_Vars_Init(&env, 5));

	ASSERT_EQ_INT(STATUS_ENV_FAIL_ARGS_EMPTY, ENV_Vars_setenv(NULL, NULL, NULL));
	ASSERT_EQ_INT(STATUS_ENV_FAIL_ARGS_EMPTY, ENV_Vars_setenv(NULL, "", NULL));

	ASSERT_EQ_INT(STATUS_ENV_FAIL_NOT_FOUND, ENV_Vars_setenv(env, "SOME_VAR", NULL));

	ASSERT_EQ_INT(STATUS_ENV_OK, ENV_Vars_setenv(env, "SOME_VAR_1", L"Value 1"));
	ASSERT_EQ_INT(STATUS_ENV_OK, ENV_Vars_setenv(env, "SOME_VAR_2", L"Value 2"));
	ASSERT_EQ_INT(STATUS_ENV_OK, ENV_Vars_setenv(env, "SOME_VAR_3", L"Value 3"));
	ASSERT_EQ_INT(STATUS_ENV_OK, ENV_Vars_setenv(env, "SOME_VAR_4", L"Value 4"));
	ASSERT_EQ_INT(STATUS_ENV_OK, ENV_Vars_setenv(env, "SOME_VAR_5", L"Value 5"));

	ASSERT_EQ_INT(STATUS_ENV_FAIL_FULL, ENV_Vars_setenv(env, "SOME_VAR_6", L"Value 6"));

	ASSERT_EQ_INT(STATUS_ENV_OK, ENV_Vars_setenv(env, "SOME_VAR_5", NULL));
	ASSERT_EQ_INT(STATUS_ENV_OK, ENV_Vars_setenv(env, "SOME_VAR_6", L"Value 6"));
	ASSERT_EQ_INT(STATUS_ENV_FAIL_FULL, ENV_Vars_setenv(env, "SOME_VAR_7", L"Value 7"));
	ASSERT_EQ_INT(L'6', env->vars[4].var[6]);

	ASSERT_EQ_INT(STATUS_ENV_OK, ENV_Vars_setenv(env, "SOME_VAR_6", L"Value 7"));
	ASSERT_EQ_INT(L'7', env->vars[4].var[6]);

	ASSERT_EQ_INT(STATUS_ENV_OK, ENV_Vars_setenv(env, "SOME_VAR_6", NULL));

	ASSERT_EQ_INT(STATUS_ENV_OK, ENV_Vars_setenv(
		env, "SOME_VAR_6",
		L"Long_Long_Long_Long_Long_Long_Long_Long_Long_Long_Long_Long_"
		L"Long_Long_Long_Long_Long_Long_Long_Long_Long_Long_Long_Long_"
		L"ABCDEF0123456789"
	));
	ASSERT_EQ_INT(ENV_VAR_ENTITY_MAX_LENGTH  - 1, PORTABLE_u_strlen(env->vars[4].var));
	ASSERT_EQ_INT(L'0', env->vars[4].var[ENV_VAR_ENTITY_MAX_LENGTH - 2]);
	ASSERT_EQ_INT(UNICODE_NULL, env->vars[4].var[ENV_VAR_ENTITY_MAX_LENGTH - 1]);

	MEM_Free(env);
	MEM_Free(env->vars);
}

EP3_INTERNAL void test_ENV_Vars_getenv(void) {
	ENV_VAR_T *env = NULL;

	ASSERT_EQ_INT(STATUS_ENV_OK, ENV_Vars_Init(&env, 5));

	ASSERT_EQ_INT(STATUS_ENV_OK, ENV_Vars_setenv(env, "SOME_VAR_1", L"Value 1"));
	ASSERT_EQ_INT(STATUS_ENV_OK, ENV_Vars_setenv(env, "SOME_VAR_2", L"Value 2"));
	ASSERT_EQ_INT(STATUS_ENV_OK, ENV_Vars_setenv(env, "SOME_VAR_3", L"Value 3"));
	ASSERT_EQ_INT(STATUS_ENV_OK, ENV_Vars_setenv(env, "SOME_VAR_4", L"Value 4"));
	ASSERT_EQ_INT(STATUS_ENV_OK, ENV_Vars_setenv(env, "SOME_VAR_5", L"Value 5"));

	ASSERT_NULL(ENV_Vars_getenv(env, NULL));
	ASSERT_NULL(ENV_Vars_getenv(env, ""));
	ASSERT_NULL(ENV_Vars_getenv(env, "SOME_VAR_6"));

	ASSERT_NOT_NULL(ENV_Vars_getenv(env, "SOME_VAR_1"));
	ASSERT_NOT_NULL(ENV_Vars_getenv(env, "SOME_VAR_2"));
	ASSERT_NOT_NULL(ENV_Vars_getenv(env, "SOME_VAR_3"));
	ASSERT_NOT_NULL(ENV_Vars_getenv(env, "SOME_VAR_4"));
	ASSERT_NOT_NULL(ENV_Vars_getenv(env, "SOME_VAR_5"));

	const WCHAR *env_var = ENV_Vars_getenv(env, "SOME_VAR_3");
	ASSERT_EQ_INT(L'3', env_var[6]);
	ASSERT_EQ_INT(UNICODE_NULL, env_var[7]);

	MEM_Free(env);
	MEM_Free(env->vars);
}

EP3_INTERNAL void test_EP3_ENV_setenv(void) {
	ASSERT_EQ_INT(STATUS_ENV_FAIL, EP3_ENV_setenv("SOME_VAR", L"SOME VALUE"));
}

EP3_INTERNAL void test_EP3_ENV_getenv(void) {
	ASSERT_NULL(EP3_ENV_getenv("SOME_VAR"));
}

EP3_INTERNAL void test_P2K_EP3_Env_Vars(void) {
	RUN_TEST(test_ENV_Vars_Init);

	RUN_TEST(test_ENV_Vars_Get_Idx);

	RUN_TEST(test_ENV_Vars_setenv);
	RUN_TEST(test_ENV_Vars_getenv);

	RUN_TEST(test_EP3_ENV_setenv);
	RUN_TEST(test_EP3_ENV_getenv);
}

int main(void) {
	test_P2K_EP3_Env_Vars();
	return RESULT_OK;
}
