#include <P2K_SDK_Base.h>
#include <P2K_C_Lib.h>
#include <P2K_UIS_Ustring.h>
#include <P2K_UIS_Ustring_Portable.h>

#include <P2K_EP3_CFG_Config.h>

#include <P2K_EP3_Test.h>

EP3_INTERNAL void test_CFG_Directive(void) {
	ASSERT_FALSE(CFG_Directive(NULL));
	ASSERT_FALSE(CFG_Directive(""));
	ASSERT_FALSE(CFG_Directive("\0"));
	ASSERT_FALSE(CFG_Directive(" "));
	ASSERT_FALSE(CFG_Directive("#"));
	ASSERT_FALSE(CFG_Directive(" #"));
	ASSERT_FALSE(CFG_Directive("# "));
	ASSERT_FALSE(CFG_Directive("\n"));
	ASSERT_FALSE(CFG_Directive(" \n"));
	ASSERT_FALSE(CFG_Directive("\r\n"));
	ASSERT_FALSE(CFG_Directive(" \r\n"));
	ASSERT_FALSE(CFG_Directive(";"));
	ASSERT_FALSE(CFG_Directive("; "));
	ASSERT_FALSE(CFG_Directive(" ;"));
	ASSERT_FALSE(CFG_Directive("\t"));
	ASSERT_FALSE(CFG_Directive(" \t"));
	ASSERT_FALSE(CFG_Directive("\t "));
	ASSERT_TRUE(CFG_Directive("max_value"));
}

EP3_INTERNAL void test_CFG_Skip_Line_Spaces(void) {
	const char *test_1 = " string starting with space";
	CFG_Skip_Line_Spaces(&test_1);
	ASSERT_EQ_STR("string starting with space", test_1);

	const char *test_2 = "\tstring starting with tab";
	CFG_Skip_Line_Spaces(&test_2);
	ASSERT_EQ_STR("string starting with tab", test_2);

	const char *test_3 = "      string starting with spaces";
	CFG_Skip_Line_Spaces(&test_3);
	ASSERT_EQ_STR("string starting with spaces", test_3);

	const char *test_4 = "\t\t\t\t\tstring starting with tabs";
	CFG_Skip_Line_Spaces(&test_4);
	ASSERT_EQ_STR("string starting with tabs", test_4);

	const char *test_5 = " \t \t string starting with whitespaces";
	CFG_Skip_Line_Spaces(&test_5);
	ASSERT_EQ_STR("string starting with whitespaces", test_5);
}

EP3_INTERNAL void test_CFG_Read_Token(void) {
	char token[CFG_TOKEN_STR_MAX_LENGTH] = { ASCII_NULL };
	const char *test_1 = "max_value 16\n";
	ASSERT_EQ_INT(9, CFG_Read_Token(token, &test_1, CFG_TOKEN_STR_MAX_LENGTH));
	ASSERT_EQ_STR("max_value", token);

	const char *test_2 = " max_lib 16\n";
	ASSERT_EQ_INT(7, CFG_Read_Token(token, &test_2, CFG_TOKEN_STR_MAX_LENGTH));
	ASSERT_EQ_STR("max_lib", token);

	const char *test_3 = "\t max_thing 16\n";
	ASSERT_EQ_INT(9, CFG_Read_Token(token, &test_3, CFG_TOKEN_STR_MAX_LENGTH));
	ASSERT_EQ_STR("max_thing", token);

	const char *test_4 = "\r\nmax_line 16\n";
	ASSERT_EQ_INT(0, CFG_Read_Token(token, &test_4, CFG_TOKEN_STR_MAX_LENGTH));
	ASSERT_EQ_INT(ASCII_NULL, token[0]);

	const char *test_5 = "long_long_long_long_long_long_long_long_long_long_long_long_long_line 16\n";
	ASSERT_EQ_INT(63, CFG_Read_Token(token, &test_5, CFG_TOKEN_STR_MAX_LENGTH));
	ASSERT_EQ_STR("long_long_long_long_long_long_long_long_long_long_long_long_long_line", token);
}

EP3_INTERNAL void test_CFG_Read_Token_With_Spaces(void) {
	char token[CFG_TOKEN_STR_MAX_LENGTH] = { ASCII_NULL };
	const char *test_1 = "max_value 16\n";
	ASSERT_EQ_INT(12, CFG_Read_Token_With_Spaces(token, &test_1, CFG_TOKEN_STR_MAX_LENGTH));
	ASSERT_EQ_STR("max_value 16", token);

	const char *test_2 = " max_lib 16\n";
	ASSERT_EQ_INT(10, CFG_Read_Token_With_Spaces(token, &test_2, CFG_TOKEN_STR_MAX_LENGTH));
	ASSERT_EQ_STR("max_lib 16", token);

	const char *test_3 = "\t max_thing 16\n";
	ASSERT_EQ_INT(12, CFG_Read_Token_With_Spaces(token, &test_3, CFG_TOKEN_STR_MAX_LENGTH));
	ASSERT_EQ_STR("max_thing 16", token);

	const char *test_4 = "\r\nmax_line 16\n";
	ASSERT_EQ_INT(0, CFG_Read_Token_With_Spaces(token, &test_4, CFG_TOKEN_STR_MAX_LENGTH));
	ASSERT_EQ_INT(ASCII_NULL, token[0]);

	const char *test_5 = "long_long_long_long_long_long_long_long_long_long_long_long_long_line 16\n";
	ASSERT_EQ_INT(63, CFG_Read_Token_With_Spaces(token, &test_5, CFG_TOKEN_STR_MAX_LENGTH));
	ASSERT_EQ_STR("long_long_long_long_long_long_long_long_long_long_long_long_long_line", token);

	const char *test_6 = "\t max_thing  16 \n";
	ASSERT_EQ_INT(14, CFG_Read_Token_With_Spaces(token, &test_6, CFG_TOKEN_STR_MAX_LENGTH));
	ASSERT_EQ_STR("max_thing  16 ", token);

	const char *test_7 = "\t max_thing  16 \r\n";
	ASSERT_EQ_INT(14, CFG_Read_Token_With_Spaces(token, &test_7, CFG_TOKEN_STR_MAX_LENGTH));
	ASSERT_EQ_STR("max_thing  16 ", token);
}

EP3_INTERNAL void test_CFG_Read_Integer(void) {
	const char *test_1 = "\t max_thing 16\n";
	ASSERT_EQ_INT(0, CFG_Read_Integer(&test_1));

	const char *test_2 = "\t 16\n";
	ASSERT_EQ_INT(16, CFG_Read_Integer(&test_2));

	const char *test_3 = "\t 204543345\n";
	ASSERT_EQ_INT(204543345, CFG_Read_Integer(&test_3));

	const char *test_4 = "\t 0x20454334\n";
	ASSERT_EQ_INT(0x20454334, CFG_Read_Integer(&test_4));

	const char *test_5 = "\t 0x123456789\n";
	ASSERT_EQ_INT(0x23456789, CFG_Read_Integer(&test_5));

	const char *test_6 = "16";
	ASSERT_EQ_INT(16, CFG_Read_Integer(&test_6));

	const char *test_7 = "0x20454334";
	ASSERT_EQ_INT(0x20454334, CFG_Read_Integer(&test_7));

	const char *test_8 = "0X20454334";
	ASSERT_EQ_INT(0, CFG_Read_Integer(&test_8));

	const char *test_9 = "0";
	ASSERT_EQ_INT(0, CFG_Read_Integer(&test_9));

	const char *test_A = "01";
	ASSERT_EQ_INT(1, CFG_Read_Integer(&test_A));
}

EP3_INTERNAL void test_CFG_Parse_Libpath(void) {
	CFG_GEN_T cfg;
	char path_1[CFG_MAX_LIB_PATH_LENGTH] = { ASCII_NULL };
	char path_2[CFG_MAX_LIB_PATH_LENGTH] = { ASCII_NULL };
	char path_3[CFG_MAX_LIB_PATH_LENGTH] = { ASCII_NULL };
	memset(&cfg, 0, sizeof(CFG_GEN_T));

	const char *test_01 = "\n";
	ASSERT_EQ_INT(RESULT_CFG_FAIL_AUTORUN_WITH_NO_PATH, CFG_Parse_Libpath(&cfg, test_01));
	ASSERT_EQ_INT(0, cfg.libpath_cnt);

	const char *test_02 = "\r\n";
	ASSERT_EQ_INT(RESULT_CFG_FAIL_AUTORUN_WITH_NO_PATH, CFG_Parse_Libpath(&cfg, test_02));
	ASSERT_EQ_INT(0, cfg.libpath_cnt);

	const char *test_03 = " \n";
	ASSERT_EQ_INT(RESULT_CFG_FAIL_AUTORUN_WITH_NO_PATH, CFG_Parse_Libpath(&cfg, test_03));
	ASSERT_EQ_INT(0, cfg.libpath_cnt);

	const char *test_04 = " \r\n";
	ASSERT_EQ_INT(RESULT_CFG_FAIL_AUTORUN_WITH_NO_PATH, CFG_Parse_Libpath(&cfg, test_04));
	ASSERT_EQ_INT(0, cfg.libpath_cnt);

	const char *test_05 = " ";
	ASSERT_EQ_INT(RESULT_CFG_FAIL_AUTORUN_WITH_NO_PATH, CFG_Parse_Libpath(&cfg, test_05));
	ASSERT_EQ_INT(0, cfg.libpath_cnt);

	const char *test_06 = "/";
	ASSERT_EQ_INT(RESULT_CFG_OK, CFG_Parse_Libpath(&cfg, test_06));
	ASSERT_EQ_INT(1, cfg.libpath_cnt);
	PORTABLE_u_utoa(cfg.libpath[0].path, path_1);
	ASSERT_EQ_STR("/", path_1);

	const char *test_07 = " /";
	ASSERT_EQ_INT(RESULT_CFG_OK, CFG_Parse_Libpath(&cfg, test_07));
	ASSERT_EQ_INT(1, cfg.libpath_cnt);
	PORTABLE_u_utoa(cfg.libpath[0].path, path_1);
	ASSERT_EQ_STR("/", path_1);

	const char *test_08 = "/a";
	ASSERT_EQ_INT(RESULT_CFG_OK, CFG_Parse_Libpath(&cfg, test_08));
	ASSERT_EQ_INT(1, cfg.libpath_cnt);
	PORTABLE_u_utoa(cfg.libpath[0].path, path_1);
	ASSERT_EQ_STR("/a", path_1);

	const char *test_09 = "/a/elf";
	ASSERT_EQ_INT(RESULT_CFG_OK, CFG_Parse_Libpath(&cfg, test_09));
	ASSERT_EQ_INT(1, cfg.libpath_cnt);
	PORTABLE_u_utoa(cfg.libpath[0].path, path_1);
	ASSERT_EQ_STR("/a/elf", path_1);

	const char *test_10 = "/a/elf/lib";
	ASSERT_EQ_INT(RESULT_CFG_OK, CFG_Parse_Libpath(&cfg, test_10));
	ASSERT_EQ_INT(1, cfg.libpath_cnt);
	PORTABLE_u_utoa(cfg.libpath[0].path, path_1);
	ASSERT_EQ_STR("/a/elf/lib", path_1);

	const char *test_11 = "/a/elf/lib /b/elf/lib";
	ASSERT_EQ_INT(RESULT_CFG_OK, CFG_Parse_Libpath(&cfg, test_11));
	ASSERT_EQ_INT(2, cfg.libpath_cnt);
	PORTABLE_u_utoa(cfg.libpath[0].path, path_1);
	PORTABLE_u_utoa(cfg.libpath[1].path, path_2);
	ASSERT_EQ_STR("/a/elf/lib", path_1);
	ASSERT_EQ_STR("/b/elf/lib", path_2);

	const char *test_12 = "/a/elf/lib /b/elf/lib /c/elf/lib";
	ASSERT_EQ_INT(RESULT_CFG_OK, CFG_Parse_Libpath(&cfg, test_12));
	ASSERT_EQ_INT(3, cfg.libpath_cnt);
	PORTABLE_u_utoa(cfg.libpath[0].path, path_1);
	PORTABLE_u_utoa(cfg.libpath[1].path, path_2);
	PORTABLE_u_utoa(cfg.libpath[2].path, path_3);
	ASSERT_EQ_STR("/a/elf/lib", path_1);
	ASSERT_EQ_STR("/b/elf/lib", path_2);
	ASSERT_EQ_STR("/c/elf/lib", path_3);

	const char *test_13 = "/a/elf/lib   /b/elf/lib     /c/elf/lib";
	ASSERT_EQ_INT(RESULT_CFG_OK, CFG_Parse_Libpath(&cfg, test_13));
	ASSERT_EQ_INT(3, cfg.libpath_cnt);
	PORTABLE_u_utoa(cfg.libpath[0].path, path_1);
	PORTABLE_u_utoa(cfg.libpath[1].path, path_2);
	PORTABLE_u_utoa(cfg.libpath[2].path, path_3);
	ASSERT_EQ_STR("/a/elf/lib", path_1);
	ASSERT_EQ_STR("/b/elf/lib", path_2);
	ASSERT_EQ_STR("/c/elf/lib", path_3);

	const char *test_14 = "/a/elf/lib \t /b/elf/lib  \t  /c/elf/lib\n";
	ASSERT_EQ_INT(RESULT_CFG_OK, CFG_Parse_Libpath(&cfg, test_14));
	ASSERT_EQ_INT(3, cfg.libpath_cnt);
	PORTABLE_u_utoa(cfg.libpath[0].path, path_1);
	PORTABLE_u_utoa(cfg.libpath[1].path, path_2);
	PORTABLE_u_utoa(cfg.libpath[2].path, path_3);
	ASSERT_EQ_STR("/a/elf/lib", path_1);
	ASSERT_EQ_STR("/b/elf/lib", path_2);
	ASSERT_EQ_STR("/c/elf/lib", path_3);

	const char *test_15 = "/a/elf/lib \t /b/elf/lib  \t  /c/elf/lib\r\n";
	ASSERT_EQ_INT(RESULT_CFG_OK, CFG_Parse_Libpath(&cfg, test_15));
	ASSERT_EQ_INT(3, cfg.libpath_cnt);
	PORTABLE_u_utoa(cfg.libpath[0].path, path_1);
	PORTABLE_u_utoa(cfg.libpath[1].path, path_2);
	PORTABLE_u_utoa(cfg.libpath[2].path, path_3);
	ASSERT_EQ_STR("/a/elf/lib", path_1);
	ASSERT_EQ_STR("/b/elf/lib", path_2);
	ASSERT_EQ_STR("/c/elf/lib", path_3);

	const char *test_16 = "/a/elf/lib \t /b/elf/lib  \t  /c/elf/lib/long/long \r\n";
	ASSERT_EQ_INT(RESULT_CFG_OK, CFG_Parse_Libpath(&cfg, test_16));
	ASSERT_EQ_INT(3, cfg.libpath_cnt);
	PORTABLE_u_utoa(cfg.libpath[0].path, path_1);
	PORTABLE_u_utoa(cfg.libpath[1].path, path_2);
	PORTABLE_u_utoa(cfg.libpath[2].path, path_3);
	ASSERT_EQ_STR("/a/elf/lib", path_1);
	ASSERT_EQ_STR("/b/elf/lib", path_2);
	ASSERT_EQ_STR("/c/elf/lib/long", path_3);
}

EP3_INTERNAL void test_CFG_Parse_Autorun(void) {
	CFG_AUTO_RUN_T run;
	char path[CFG_MAX_AUTO_RUN_PATH_LENGTH] = { ASCII_NULL };
	char args[CFG_MAX_AUTO_RUN_PATH_LENGTH] = { ASCII_NULL };
	memset(&run, 0, sizeof(CFG_AUTO_RUN_T));

	const char *test_01 = "\n";
	ASSERT_EQ_INT(RESULT_CFG_FAIL_AUTORUN_WITH_NO_PATH, CFG_Parse_Autorun(&run, test_01));

	const char *test_02 = "\r\n";
	ASSERT_EQ_INT(RESULT_CFG_FAIL_AUTORUN_WITH_NO_PATH, CFG_Parse_Autorun(&run, test_02));

	const char *test_03 = " \n";
	ASSERT_EQ_INT(RESULT_CFG_FAIL_AUTORUN_WITH_NO_PATH, CFG_Parse_Autorun(&run, test_03));

	const char *test_04 = " \r\n";
	ASSERT_EQ_INT(RESULT_CFG_FAIL_AUTORUN_WITH_NO_PATH, CFG_Parse_Autorun(&run, test_04));

	const char *test_05 = " ";
	ASSERT_EQ_INT(RESULT_CFG_FAIL_AUTORUN_WITH_NO_PATH, CFG_Parse_Autorun(&run, test_05));

	const char *test_06 = "/a/test.elf";
	ASSERT_EQ_INT(RESULT_CFG_OK, CFG_Parse_Autorun(&run, test_06));
	PORTABLE_u_utoa(run.path, path);
	ASSERT_EQ_STR("/a/test.elf", path);

	const char *test_07 = "/a/test.elf ";
	ASSERT_EQ_INT(RESULT_CFG_OK, CFG_Parse_Autorun(&run, test_07));
	PORTABLE_u_utoa(run.path, path);
	ASSERT_EQ_STR("/a/test.elf", path);

	const char *test_08 = "/a/test.elf 1123123";
	ASSERT_EQ_INT(RESULT_CFG_OK, CFG_Parse_Autorun(&run, test_08));
	PORTABLE_u_utoa(run.path, path);
	ASSERT_EQ_STR("/a/test.elf", path);

	const char *test_09 = "/a/test.elf 0x8000";
	ASSERT_EQ_INT(RESULT_CFG_OK, CFG_Parse_Autorun(&run, test_09));
	PORTABLE_u_utoa(run.path, path);
	ASSERT_EQ_STR("/a/test.elf", path);
	ASSERT_EQ_INT(0x8000, run.event);

	const char *test_10 = "/a/test.elf 0x80000000";
	ASSERT_EQ_INT(RESULT_CFG_OK, CFG_Parse_Autorun(&run, test_10));
	PORTABLE_u_utoa(run.path, path);
	ASSERT_EQ_STR("/a/test.elf", path);
	ASSERT_EQ_INT(0x80000000, run.event);

	const char *test_11 = "/a/test.elf 0x00000000";
	ASSERT_EQ_INT(RESULT_CFG_FAIL_AUTORUN_EVENT_IS_NULL, CFG_Parse_Autorun(&run, test_11));
	PORTABLE_u_utoa(run.path, path);
	ASSERT_EQ_STR("/a/test.elf", path);
	ASSERT_EQ_INT(0x00000000, run.event);

	const char *test_12 = "/a/test.elf 0x0";
	ASSERT_EQ_INT(RESULT_CFG_FAIL_AUTORUN_EVENT_IS_NULL, CFG_Parse_Autorun(&run, test_12));
	PORTABLE_u_utoa(run.path, path);
	ASSERT_EQ_STR("/a/test.elf", path);
	ASSERT_EQ_INT(0x00000000, run.event);

	const char *test_13 = "/a/test.elf test args\r\n";
	ASSERT_EQ_INT(RESULT_CFG_OK, CFG_Parse_Autorun(&run, test_13));
	PORTABLE_u_utoa(run.path, path);
	PORTABLE_u_utoa(run.args, args);
	ASSERT_EQ_STR("/a/test.elf", path);
	ASSERT_EQ_STR("test args", args);
	ASSERT_EQ_INT(0x00000000, run.event);

	const char *test_14 = "/a/test.elf test   args   \n";
	ASSERT_EQ_INT(RESULT_CFG_OK, CFG_Parse_Autorun(&run, test_14));
	PORTABLE_u_utoa(run.path, path);
	PORTABLE_u_utoa(run.args, args);
	ASSERT_EQ_STR("/a/test.elf", path);
	ASSERT_EQ_STR("test   args   ", args);
	ASSERT_EQ_INT(0x00000000, run.event);

	const char *test_15 = "/a/test.elf 0x4000 test   args  \t\r\n";
	ASSERT_EQ_INT(RESULT_CFG_OK, CFG_Parse_Autorun(&run, test_15));
	PORTABLE_u_utoa(run.path, path);
	PORTABLE_u_utoa(run.args, args);
	ASSERT_EQ_STR("/a/test.elf", path);
	ASSERT_EQ_STR("test   args  \t", args);
	ASSERT_EQ_INT(0x00004000, run.event);

	const char *test_16 = "/a/test.elf 0xA0000000 arg1 arg2 arg3\n";
	ASSERT_EQ_INT(RESULT_CFG_OK, CFG_Parse_Autorun(&run, test_16));
	PORTABLE_u_utoa(run.path, path);
	PORTABLE_u_utoa(run.args, args);
	ASSERT_EQ_STR("/a/test.elf", path);
	ASSERT_EQ_STR("arg1 arg2 arg3", args);
	ASSERT_EQ_INT(0xA0000000, run.event);

	const char *test_17 = "/a/test_long_long_long_long_long_long_long_long_long_long_long_long_long.elf 0xA0000000 arg1 arg2 arg3\n";
	ASSERT_EQ_INT(RESULT_CFG_OK, CFG_Parse_Autorun(&run, test_17));
	PORTABLE_u_utoa(run.path, path);
	PORTABLE_u_utoa(run.args, args);
	ASSERT_EQ_STR("/a/test_long_long_long_long_long_long_long_long_long_long_long_", path);
	ASSERT_EQ_STR("arg1 arg2 arg3", args);
	ASSERT_EQ_INT(0xA0000000, run.event);

	const char *test_18 = "/a/test.elf 0xA0000000 arg1 arg2 arg3 long long long long long long long long long long long\n";
	ASSERT_EQ_INT(RESULT_CFG_OK, CFG_Parse_Autorun(&run, test_18));
	PORTABLE_u_utoa(run.path, path);
	PORTABLE_u_utoa(run.args, args);
	ASSERT_EQ_STR("/a/test.elf", path);
	ASSERT_EQ_STR("arg1 arg2 arg3 long long long long long long long long long lon", args);
	ASSERT_EQ_INT(0xA0000000, run.event);

	const char *test_19 = "/a/test_long_long_long_long_long_long_long_long_long_long_long_long_long.elf 0xA0000000 arg1 arg2 arg3 long long long long long long long long long long long\n";
	ASSERT_EQ_INT(RESULT_CFG_OK, CFG_Parse_Autorun(&run, test_19));
	PORTABLE_u_utoa(run.path, path);
	PORTABLE_u_utoa(run.args, args);
	ASSERT_EQ_STR("/a/test_long_long_long_long_long_long_long_long_long_long_long_", path);
	ASSERT_EQ_STR("arg1 arg2 arg3 long long long long long long long long long lon", args);
	ASSERT_EQ_INT(0xA0000000, run.event);

	const char *test_20 = "/a/test.elf 0x arg1 arg2 arg3\n";
	ASSERT_EQ_INT(RESULT_CFG_FAIL_AUTORUN_EVENT_IS_NULL, CFG_Parse_Autorun(&run, test_20));
	PORTABLE_u_utoa(run.path, path);
	ASSERT_EQ_STR("/a/test.elf", path);
	ASSERT_EQ_INT(0x00000000, run.event);
}

EP3_INTERNAL void test_CFG_General_Parse(void) {
	CFG_GEN_T cfg = { 0 };
	const char *test_01 = "";
	ASSERT_EQ_INT(RESULT_CFG_FAIL_NULL_ARG, CFG_General_Parse(NULL, test_01));
	ASSERT_EQ_INT(RESULT_CFG_FAIL_EMPTY_STRING, CFG_General_Parse(&cfg, test_01));

	const char *test_02 = "libpath \r\n";
	ASSERT_EQ_INT(RESULT_CFG_FAIL_LIBPATH_CANNOT_PARSE, CFG_General_Parse(&cfg, test_02));

	const char *test_03 = "autorun \r\n";
	ASSERT_EQ_INT(RESULT_CFG_FAIL_AUTORUN_CANNOT_PARSE, CFG_General_Parse(&cfg, test_03));

	char ascii_buf[1024];
	const char *test_04 =
		"# Dynamic and maximum number of entities within the global symbol library.\r\n"
		"# This includes service inner entries, system entries and symbols added from .so libraries.\r\n"
		"# Each symbol occupies 8 bytes for its 32-bit FNV1A32 hash and 32-bit value.\r\n"
		"max_def 1024\r\n"
		"\r\n"
		"# The maximum number of executables of all types running in the system simultaneously.\r\n"
		"# Dynamic .so libraries are also considered separate executables.\r\n"
		"max_exe 8\r\n"
		"\r\n"
		"# The maximum number of environment variables.\r\n"
		"max_env 8\r\n"
		"\r\n"
		"# Extra directories to search .so libraries (trailing slash optional, up to 3 path).\r\n"
		"libpath /a/elf /b/elf /c/elf\r\n"
		"\r\n"
		"# Autorun values.\r\n"
		"# autorun <path> [event] [args...]\r\n"
		"autorun /a/elf/hello.elf 0xA000A000 hello world\r\n"
		"autorun /a/elf/world.elf\r\n"
	;
	ASSERT_EQ_INT(RESULT_CFG_OK, CFG_General_Parse(&cfg, test_04));
	ASSERT_EQ_INT(1024, cfg.max_def);
	ASSERT_EQ_INT(8, cfg.max_exe);
	ASSERT_EQ_INT(8, cfg.max_env);
	ASSERT_EQ_INT(3, cfg.libpath_cnt);
	ASSERT_EQ_INT(2, cfg.autorun_cnt);
	PORTABLE_u_utoa(cfg.libpath[0].path, ascii_buf);
	ASSERT_EQ_STR("/a/elf", ascii_buf);
	PORTABLE_u_utoa(cfg.libpath[1].path, ascii_buf);
	ASSERT_EQ_STR("/b/elf", ascii_buf);
	PORTABLE_u_utoa(cfg.libpath[2].path, ascii_buf);
	ASSERT_EQ_STR("/c/elf", ascii_buf);

	PORTABLE_u_utoa(cfg.autorun[0].path, ascii_buf);
	ASSERT_EQ_STR("/a/elf/hello.elf", ascii_buf);
	ASSERT_EQ_INT(0xA000A000, cfg.autorun[0].event);
	PORTABLE_u_utoa(cfg.autorun[0].args, ascii_buf);
	ASSERT_EQ_STR("hello world", ascii_buf);

	PORTABLE_u_utoa(cfg.autorun[1].path, ascii_buf);
	ASSERT_EQ_STR("/a/elf/world.elf", ascii_buf);
	ASSERT_EQ_INT(0x00000000, cfg.autorun[1].event);
	ASSERT_EQ_INT(UNICODE_NULL, cfg.autorun[1].args[0]);
	ASSERT_EQ_INT(UNICODE_NULL, cfg.autorun[1].args[1]);

	memset(&cfg, 0, sizeof(CFG_GEN_T));
	const char *test_05 =
		"# Dynamic and maximum number of entities within the global symbol library.\n"
		"# This includes service inner entries, system entries and symbols added from .so libraries.\n"
		"# Each symbol occupies 8 bytes for its 32-bit FNV1A32 hash and 32-bit value.\n"
		"max_def 2048\n"
		"\n"
		"# The maximum number of executables of all types running in the system simultaneously.\n"
		"# Dynamic .so libraries are also considered separate executables.\n"
		"max_exe 16\n"
		"\n"
		"# The maximum number of environment variables.\n"
		"max_env 16\n"
		"\n"
		"# Extra directories to search .so libraries (trailing slash optional, up to 3 path).\n"
		"libpath /a/elf\n"
		"\n"
		"# Autorun values.\n"
		"# autorun <path> [event] [args...]\n"
		"autorun /a/elf/world.elf\n"
	;
	ASSERT_EQ_INT(RESULT_CFG_OK, CFG_General_Parse(&cfg, test_05));
	ASSERT_EQ_INT(2048, cfg.max_def);
	ASSERT_EQ_INT(16, cfg.max_exe);
	ASSERT_EQ_INT(16, cfg.max_env);
	ASSERT_EQ_INT(1, cfg.libpath_cnt);
	ASSERT_EQ_INT(1, cfg.autorun_cnt);
	PORTABLE_u_utoa(cfg.libpath[0].path, ascii_buf);
	ASSERT_EQ_STR("/a/elf", ascii_buf);

	PORTABLE_u_utoa(cfg.autorun[0].path, ascii_buf);
	ASSERT_EQ_STR("/a/elf/world.elf", ascii_buf);
	ASSERT_EQ_INT(0x00000000, cfg.autorun[0].event);
	ASSERT_EQ_INT(UNICODE_NULL, cfg.autorun[0].args[0]);
	ASSERT_EQ_INT(UNICODE_NULL, cfg.autorun[0].args[1]);
}

EP3_INTERNAL void test_CFG_Executable_Parse(void) {
	CFG_EXE_T cfg = { 0 };

	const char *test_01 = "";
	ASSERT_EQ_INT(RESULT_CFG_FAIL_NULL_ARG, CFG_Executable_Parse(NULL, test_01));
	ASSERT_EQ_INT(RESULT_CFG_FAIL_EMPTY_STRING, CFG_Executable_Parse(&cfg, test_01));

	const char *test_02 = "load_addr \r\n";
	ASSERT_EQ_INT(RESULT_CFG_FAIL_LOAD_ADDR_IS_NULL, CFG_Executable_Parse(&cfg, test_02));

	const char *test_03 = "leave_it \r\n";
	ASSERT_EQ_INT(RESULT_CFG_FAIL_LOAD_ADDR_IS_NULL, CFG_Executable_Parse(&cfg, test_03));

	const char *test_04 =
		"# The address at which the executable code will be loaded.\r\n"
		"# Should be 4-byte aligned.\r\n"
		"addr_load 0x03FC0000\r\n"
		"\r\n"
		"# Save (clone copy) original memory block from `addr_load` before loading.\r\n"
		"addr_save 1\r\n"
		"\r\n"
		"# Set address bit for Thumb architecture and other.\r\n"
		"addr_bit 1\r\n"
	;
	ASSERT_EQ_INT(RESULT_CFG_OK, CFG_Executable_Parse(&cfg, test_04));
	ASSERT_EQ_INT(0x03FC0000, cfg.addr_load);
	ASSERT_EQ_INT(1, cfg.addr_save);
	ASSERT_EQ_INT(1, cfg.addr_bit);

	const char *test_05 =
		"# The address at which the executable code will be loaded.\r\n"
		"# Should be 4-byte aligned.\r\n"
		"addr_load 0xA000A000\r\n"
		"\r\n"
		"# Save (clone copy) original memory block from `addr_load` before loading.\r\n"
		"addr_save 0\r\n"
		"\r\n"
		"# Set address bit for Thumb architecture and other.\r\n"
		"addr_bit 0\r\n"
	;
	ASSERT_EQ_INT(RESULT_CFG_OK, CFG_Executable_Parse(&cfg, test_05));
	ASSERT_EQ_INT(0xA000A000, cfg.addr_load);
	ASSERT_EQ_INT(0, cfg.addr_save);
	ASSERT_EQ_INT(0, cfg.addr_bit);

	const char *test_06 =
		"# The address at which the executable code will be loaded.\r\n"
		"# Should be 4-byte aligned.\r\n"
		"\r\n"
	;
	ASSERT_EQ_INT(RESULT_CFG_FAIL_LOAD_ADDR_IS_NULL, CFG_Executable_Parse(&cfg, test_06));

	const char *test_07 =
		"# The address at which the executable code will be loaded.\r\n"
		"# Should be 4-byte aligned.\r\n"
		"addr_load 0xA000A000\r\n"
		"\r\n"
	;
	ASSERT_EQ_INT(RESULT_CFG_OK, CFG_Executable_Parse(&cfg, test_07));
	ASSERT_EQ_INT(0xA000A000, cfg.addr_load);
	ASSERT_EQ_INT(0, cfg.addr_save);
	ASSERT_EQ_INT(0, cfg.addr_bit);
}

EP3_INTERNAL void test_CFG_General_Load(void) {
	CFG_GEN_T cfg = { 0 };

	ASSERT_EQ_INT(RESULT_CFG_FAIL_NULL_ARG, CFG_General_Load(NULL, NULL));
	ASSERT_EQ_INT(RESULT_CFG_FAIL_EMPTY_STRING, CFG_General_Load(&cfg, NULL));
	ASSERT_EQ_INT(RESULT_CFG_FAIL_EMPTY_STRING, CFG_General_Load(&cfg, ""));

	ASSERT_EQ_INT(RESULT_CFG_FAIL_FILE_NOT_FOUND, CFG_General_Load(&cfg, " "));
	ASSERT_EQ_INT(RESULT_CFG_FAIL_FILE_NOT_FOUND, CFG_General_Load(&cfg, "not_found.cfg"));
	ASSERT_EQ_INT(RESULT_CFG_FAIL_FILE_TOO_SMALL, CFG_General_Load(&cfg, "ep3_small.cfg"));

	ASSERT_EQ_INT(RESULT_CFG_OK, CFG_General_Load(&cfg, EP3_ELF_LDR_CFG_NAME));
	ASSERT_EQ_INT(RESULT_CFG_OK, CFG_General_Load(&cfg, "ep3_crlf.cfg"));
	ASSERT_EQ_INT(RESULT_CFG_OK, CFG_General_Load(&cfg, "ep3_no_lf.cfg"));
	ASSERT_EQ_INT(RESULT_CFG_OK, CFG_General_Load(&cfg, "ep3_no_crlf.cfg"));
}

EP3_INTERNAL void test_CFG_Executable_Load(void) {
	CFG_EXE_T cfg = { 0 };

	ASSERT_EQ_INT(RESULT_CFG_FAIL_NULL_ARG, CFG_Executable_Load(NULL, NULL));
	ASSERT_EQ_INT(RESULT_CFG_FAIL_EMPTY_STRING, CFG_Executable_Load(&cfg, NULL));
	ASSERT_EQ_INT(RESULT_CFG_FAIL_EMPTY_STRING, CFG_Executable_Load(&cfg, L""));
	ASSERT_EQ_INT(RESULT_CFG_FAIL_FILE_TOO_LONG_NAME, CFG_Executable_Load(&cfg, L"aaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaa"));

	ASSERT_EQ_INT(RESULT_CFG_FAIL_FILE_TOO_SMALL, CFG_Executable_Load(&cfg, L" "));
	ASSERT_EQ_INT(RESULT_CFG_FAIL_FILE_TOO_SMALL, CFG_Executable_Load(&cfg, L"not_found.elf"));

	ASSERT_EQ_INT(RESULT_CFG_OK, CFG_Executable_Load(&cfg, L"hello.elf"));
	ASSERT_EQ_INT(RESULT_CFG_OK, CFG_Executable_Load(&cfg, L"hello_crlf.elf"));
	ASSERT_EQ_INT(RESULT_CFG_OK, CFG_Executable_Load(&cfg, L"hello_no_lf.elf"));
	ASSERT_EQ_INT(RESULT_CFG_OK, CFG_Executable_Load(&cfg, L"hello_no_crlf.elf"));
}

EP3_INTERNAL void test_P2K_EP3_CFG_Config(void) {
	RUN_TEST(test_CFG_Directive);
	RUN_TEST(test_CFG_Skip_Line_Spaces);

	RUN_TEST(test_CFG_Read_Token);
	RUN_TEST(test_CFG_Read_Token_With_Spaces);
	RUN_TEST(test_CFG_Read_Integer);

	RUN_TEST(test_CFG_Parse_Libpath);
	RUN_TEST(test_CFG_Parse_Autorun);

	RUN_TEST(test_CFG_General_Parse);
	RUN_TEST(test_CFG_Executable_Parse);
	RUN_TEST(test_CFG_General_Load);
	RUN_TEST(test_CFG_Executable_Load);
}

int main(void) {
	test_P2K_EP3_CFG_Config();
	return RESULT_OK;
}
