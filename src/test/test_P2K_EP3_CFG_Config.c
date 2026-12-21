#include <P2K_SDK_Base.h>
#include <P2K_DL_File_System.h>
#include <P2K_UIS_Ustring_Portable.h>

#include <P2K_EP3_Test.h>

#include <P2K_EP3_Base.h>
#include <P2K_EP3_Args.h>
#include <P2K_EP3_File_System.h>
#include <P2K_EP3_CFG_Config.h>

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
	ASSERT_EQ_STR("long_long_long_long_long_long_long_long_long_long_long_long_lon", token);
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
	ASSERT_EQ_STR("long_long_long_long_long_long_long_long_long_long_long_long_lon", token);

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
	char path_1[BSG_MAX_DIR_PATH_LENGTH] = { ASCII_NULL };
	char path_2[BSG_MAX_DIR_PATH_LENGTH] = { ASCII_NULL };
	char path_3[BSG_MAX_DIR_PATH_LENGTH] = { ASCII_NULL };
	memset(&cfg, 0, sizeof(CFG_GEN_T));
	cfg.libpath_max = 3;
	cfg.libpath = malloc(sizeof(CFG_LIB_PATH_T) * cfg.libpath_max);

	const char *test_01 = "\n";
	ASSERT_EQ_INT(STATUS_CFG_FAIL_PARSE_TOKEN_EMPTY, CFG_Parse_Libpath(&cfg, test_01));
	ASSERT_EQ_INT(0, cfg.libpath_cnt);

	const char *test_02 = "\r\n";
	ASSERT_EQ_INT(STATUS_CFG_FAIL_PARSE_TOKEN_EMPTY, CFG_Parse_Libpath(&cfg, test_02));
	ASSERT_EQ_INT(0, cfg.libpath_cnt);

	const char *test_03 = " \n";
	ASSERT_EQ_INT(STATUS_CFG_FAIL_PARSE_TOKEN_EMPTY, CFG_Parse_Libpath(&cfg, test_03));
	ASSERT_EQ_INT(0, cfg.libpath_cnt);

	const char *test_04 = " \r\n";
	ASSERT_EQ_INT(STATUS_CFG_FAIL_PARSE_TOKEN_EMPTY, CFG_Parse_Libpath(&cfg, test_04));
	ASSERT_EQ_INT(0, cfg.libpath_cnt);

	const char *test_05 = " ";
	ASSERT_EQ_INT(STATUS_CFG_FAIL_PARSE_TOKEN_EMPTY, CFG_Parse_Libpath(&cfg, test_05));
	ASSERT_EQ_INT(0, cfg.libpath_cnt);

	const char *test_06 = "/";
	ASSERT_EQ_INT(STATUS_CFG_OK_PARSE, CFG_Parse_Libpath(&cfg, test_06));
	ASSERT_EQ_INT(1, cfg.libpath_cnt);
	PORTABLE_u_utoa(cfg.libpath[0].path, path_1);
	ASSERT_EQ_STR("/", path_1);

	const char *test_07 = " /";
	ASSERT_EQ_INT(STATUS_CFG_OK_PARSE, CFG_Parse_Libpath(&cfg, test_07));
	ASSERT_EQ_INT(1, cfg.libpath_cnt);
	PORTABLE_u_utoa(cfg.libpath[0].path, path_1);
	ASSERT_EQ_STR("/", path_1);

	const char *test_08 = "/a";
	ASSERT_EQ_INT(STATUS_CFG_OK_PARSE, CFG_Parse_Libpath(&cfg, test_08));
	ASSERT_EQ_INT(1, cfg.libpath_cnt);
	PORTABLE_u_utoa(cfg.libpath[0].path, path_1);
	ASSERT_EQ_STR("/a", path_1);

	const char *test_09 = "/a/elf";
	ASSERT_EQ_INT(STATUS_CFG_OK_PARSE, CFG_Parse_Libpath(&cfg, test_09));
	ASSERT_EQ_INT(1, cfg.libpath_cnt);
	PORTABLE_u_utoa(cfg.libpath[0].path, path_1);
	ASSERT_EQ_STR("/a/elf", path_1);

	const char *test_10 = "/a/elf/lib";
	ASSERT_EQ_INT(STATUS_CFG_OK_PARSE, CFG_Parse_Libpath(&cfg, test_10));
	ASSERT_EQ_INT(1, cfg.libpath_cnt);
	PORTABLE_u_utoa(cfg.libpath[0].path, path_1);
	ASSERT_EQ_STR("/a/elf/lib", path_1);

	const char *test_11 = "/a/elf/lib /b/elf/lib";
	ASSERT_EQ_INT(STATUS_CFG_OK_PARSE, CFG_Parse_Libpath(&cfg, test_11));
	ASSERT_EQ_INT(2, cfg.libpath_cnt);
	PORTABLE_u_utoa(cfg.libpath[0].path, path_1);
	PORTABLE_u_utoa(cfg.libpath[1].path, path_2);
	ASSERT_EQ_STR("/a/elf/lib", path_1);
	ASSERT_EQ_STR("/b/elf/lib", path_2);

	const char *test_12 = "/a/elf/lib /b/elf/lib /c/elf/lib";
	ASSERT_EQ_INT(STATUS_CFG_OK_PARSE, CFG_Parse_Libpath(&cfg, test_12));
	ASSERT_EQ_INT(3, cfg.libpath_cnt);
	PORTABLE_u_utoa(cfg.libpath[0].path, path_1);
	PORTABLE_u_utoa(cfg.libpath[1].path, path_2);
	PORTABLE_u_utoa(cfg.libpath[2].path, path_3);
	ASSERT_EQ_STR("/a/elf/lib", path_1);
	ASSERT_EQ_STR("/b/elf/lib", path_2);
	ASSERT_EQ_STR("/c/elf/lib", path_3);

	const char *test_13 = "/a/elf/lib   /b/elf/lib     /c/elf/lib";
	ASSERT_EQ_INT(STATUS_CFG_OK_PARSE, CFG_Parse_Libpath(&cfg, test_13));
	ASSERT_EQ_INT(3, cfg.libpath_cnt);
	PORTABLE_u_utoa(cfg.libpath[0].path, path_1);
	PORTABLE_u_utoa(cfg.libpath[1].path, path_2);
	PORTABLE_u_utoa(cfg.libpath[2].path, path_3);
	ASSERT_EQ_STR("/a/elf/lib", path_1);
	ASSERT_EQ_STR("/b/elf/lib", path_2);
	ASSERT_EQ_STR("/c/elf/lib", path_3);

	const char *test_14 = "/a/elf/lib \t /b/elf/lib  \t  /c/elf/lib\n";
	ASSERT_EQ_INT(STATUS_CFG_OK_PARSE, CFG_Parse_Libpath(&cfg, test_14));
	ASSERT_EQ_INT(3, cfg.libpath_cnt);
	PORTABLE_u_utoa(cfg.libpath[0].path, path_1);
	PORTABLE_u_utoa(cfg.libpath[1].path, path_2);
	PORTABLE_u_utoa(cfg.libpath[2].path, path_3);
	ASSERT_EQ_STR("/a/elf/lib", path_1);
	ASSERT_EQ_STR("/b/elf/lib", path_2);
	ASSERT_EQ_STR("/c/elf/lib", path_3);

	const char *test_15 = "/a/elf/lib \t /b/elf/lib  \t  /c/elf/lib\r\n";
	ASSERT_EQ_INT(STATUS_CFG_OK_PARSE, CFG_Parse_Libpath(&cfg, test_15));
	ASSERT_EQ_INT(3, cfg.libpath_cnt);
	PORTABLE_u_utoa(cfg.libpath[0].path, path_1);
	PORTABLE_u_utoa(cfg.libpath[1].path, path_2);
	PORTABLE_u_utoa(cfg.libpath[2].path, path_3);
	ASSERT_EQ_STR("/a/elf/lib", path_1);
	ASSERT_EQ_STR("/b/elf/lib", path_2);
	ASSERT_EQ_STR("/c/elf/lib", path_3);

	const char *test_16 = "/a/elf/lib \t /b/elf/lib  \t  /c/elf/lib/long/long \r\n";
	ASSERT_EQ_INT(STATUS_CFG_OK_PARSE, CFG_Parse_Libpath(&cfg, test_16));
	ASSERT_EQ_INT(3, cfg.libpath_cnt);
	PORTABLE_u_utoa(cfg.libpath[0].path, path_1);
	PORTABLE_u_utoa(cfg.libpath[1].path, path_2);
	PORTABLE_u_utoa(cfg.libpath[2].path, path_3);
	ASSERT_EQ_STR("/a/elf/lib", path_1);
	ASSERT_EQ_STR("/b/elf/lib", path_2);
	ASSERT_EQ_STR("/c/elf/lib/long", path_3);

	free(cfg.libpath);
}

EP3_INTERNAL void test_CFG_Parse_Autorun(void) {
	CFG_AUTO_RUN_T run;
	char path[BSG_MAX_FILE_PATH_LENGTH] = { ASCII_NULL };
	char args[BSG_MAX_FILE_PATH_LENGTH] = { ASCII_NULL };
	memset(&run, 0, sizeof(CFG_AUTO_RUN_T));

	const char *test_01 = "\n";
	ASSERT_EQ_INT(STATUS_CFG_FAIL_PARSE_TOKEN_EMPTY, CFG_Parse_Autorun(&run, test_01));

	const char *test_02 = "\r\n";
	ASSERT_EQ_INT(STATUS_CFG_FAIL_PARSE_TOKEN_EMPTY, CFG_Parse_Autorun(&run, test_02));

	const char *test_03 = " \n";
	ASSERT_EQ_INT(STATUS_CFG_FAIL_PARSE_TOKEN_EMPTY, CFG_Parse_Autorun(&run, test_03));

	const char *test_04 = " \r\n";
	ASSERT_EQ_INT(STATUS_CFG_FAIL_PARSE_TOKEN_EMPTY, CFG_Parse_Autorun(&run, test_04));

	const char *test_05 = " ";
	ASSERT_EQ_INT(STATUS_CFG_FAIL_PARSE_TOKEN_EMPTY, CFG_Parse_Autorun(&run, test_05));

	const char *test_06 = "/a/test.elf";
	ASSERT_EQ_INT(STATUS_CFG_OK_PARSE, CFG_Parse_Autorun(&run, test_06));
	PORTABLE_u_utoa(run.path, path);
	ASSERT_EQ_STR("/a/test.elf", path);

	const char *test_07 = "/a/test.elf ";
	ASSERT_EQ_INT(STATUS_CFG_OK_PARSE, CFG_Parse_Autorun(&run, test_07));
	PORTABLE_u_utoa(run.path, path);
	ASSERT_EQ_STR("/a/test.elf", path);

	const char *test_08 = "/a/test.elf 1123123";
	ASSERT_EQ_INT(STATUS_CFG_OK_PARSE, CFG_Parse_Autorun(&run, test_08));
	PORTABLE_u_utoa(run.path, path);
	ASSERT_EQ_STR("/a/test.elf", path);

	const char *test_09 = "/a/test.elf 0x8000";
	ASSERT_EQ_INT(STATUS_CFG_OK_PARSE, CFG_Parse_Autorun(&run, test_09));
	PORTABLE_u_utoa(run.path, path);
	ASSERT_EQ_STR("/a/test.elf", path);
	ASSERT_EQ_INT(0x8000, run.event);

	const char *test_10 = "/a/test.elf 0x80000000";
	ASSERT_EQ_INT(STATUS_CFG_OK_PARSE, CFG_Parse_Autorun(&run, test_10));
	PORTABLE_u_utoa(run.path, path);
	ASSERT_EQ_STR("/a/test.elf", path);
	ASSERT_EQ_INT(0x80000000, run.event);

	const char *test_11 = "/a/test.elf test args\r\n";
	ASSERT_EQ_INT(STATUS_CFG_OK_PARSE, CFG_Parse_Autorun(&run, test_11));
	PORTABLE_u_utoa(run.path, path);
	PORTABLE_u_utoa(run.args, args);
	ASSERT_EQ_STR("/a/test.elf", path);
	ASSERT_EQ_STR("test args", args);
	ASSERT_EQ_INT(0x00000000, run.event);

	const char *test_12 = "/a/test.elf test   args   \n";
	ASSERT_EQ_INT(STATUS_CFG_OK_PARSE, CFG_Parse_Autorun(&run, test_12));
	PORTABLE_u_utoa(run.path, path);
	PORTABLE_u_utoa(run.args, args);
	ASSERT_EQ_STR("/a/test.elf", path);
	ASSERT_EQ_STR("test   args   ", args);
	ASSERT_EQ_INT(0x00000000, run.event);

	const char *test_13 = "/a/test.elf 0x4000 test   args  \t\r\n";
	ASSERT_EQ_INT(STATUS_CFG_OK_PARSE, CFG_Parse_Autorun(&run, test_13));
	PORTABLE_u_utoa(run.path, path);
	PORTABLE_u_utoa(run.args, args);
	ASSERT_EQ_STR("/a/test.elf", path);
	ASSERT_EQ_STR("test   args  \t", args);
	ASSERT_EQ_INT(0x00004000, run.event);

	const char *test_14 = "/a/test.elf 0xA0000000 arg1 arg2 arg3\n";
	ASSERT_EQ_INT(STATUS_CFG_OK_PARSE, CFG_Parse_Autorun(&run, test_14));
	PORTABLE_u_utoa(run.path, path);
	PORTABLE_u_utoa(run.args, args);
	ASSERT_EQ_STR("/a/test.elf", path);
	ASSERT_EQ_STR("arg1 arg2 arg3", args);
	ASSERT_EQ_INT(0xA0000000, run.event);

	const char *test_15 =
		"/a/test_long_long_long_long_long_long_long_long_long_long_long_long_long.elf "
		"0xA0000000 arg1 arg2 arg3\n"
	;
	ASSERT_EQ_INT(STATUS_CFG_OK_PARSE, CFG_Parse_Autorun(&run, test_15));
	PORTABLE_u_utoa(run.path, path);
	PORTABLE_u_utoa(run.args, args);
	ASSERT_EQ_STR("/a/test_long_long_long_long_long_long_long_long", path);
	ASSERT_EQ_STR("arg1 arg2 arg3", args);
	ASSERT_EQ_INT(0xA0000000, run.event);

	const char *test_16 =
		"/a/test.elf 0xA0000000 arg1 arg2 arg3 long long long long long long long long long long long\n"
	;
	ASSERT_EQ_INT(STATUS_CFG_OK_PARSE, CFG_Parse_Autorun(&run, test_16));
	PORTABLE_u_utoa(run.path, path);
	PORTABLE_u_utoa(run.args, args);
	ASSERT_EQ_STR("/a/test.elf", path);
	ASSERT_EQ_STR("arg1 arg2 arg3 long long long long long long lo", args);
	ASSERT_EQ_INT(0xA0000000, run.event);

	const char *test_17 =
		"/a/test_long_long_long_long_long_long_long_long_long_long_long_long_long.elf "
		"0xA0000000 arg1 arg2 arg3 long long long long long long long long long long long\n"
	;
	ASSERT_EQ_INT(STATUS_CFG_OK_PARSE, CFG_Parse_Autorun(&run, test_17));
	PORTABLE_u_utoa(run.path, path);
	PORTABLE_u_utoa(run.args, args);
	ASSERT_EQ_STR("/a/test_long_long_long_long_long_long_long_long", path);
	ASSERT_EQ_STR("arg1 arg2 arg3 long long long long long long lo", args);
	ASSERT_EQ_INT(0xA0000000, run.event);
}

EP3_INTERNAL void test_CFG_General_Parse(void) {
	CFG_GEN_T cfg = { 0 };
	const char *test_01 = "";
	ASSERT_EQ_INT(STATUS_CFG_FAIL_ARGS_NULL, CFG_General_Parse(NULL, test_01));
	ASSERT_EQ_INT(STATUS_CFG_FAIL_ARGS_EMPTY, CFG_General_Parse(&cfg, test_01));

	const char *test_02 = "libpath \r\n";
	ASSERT_EQ_INT(STATUS_CFG_FAIL_PARSE_LIBPATH, CFG_General_Parse(&cfg, test_02));

	const char *test_03 = "autorun \r\n";
	ASSERT_EQ_INT(STATUS_CFG_FAIL_PARSE_AUTORUN_IS_FULL, CFG_General_Parse(&cfg, test_03));

	memset(&cfg, 0, sizeof(CFG_GEN_T));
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
	ASSERT_EQ_INT(STATUS_CFG_OK_PARSE, CFG_General_Parse(&cfg, test_04));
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
	free(cfg.libpath);
	free(cfg.autorun);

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
	ASSERT_EQ_INT(STATUS_CFG_OK_PARSE, CFG_General_Parse(&cfg, test_05));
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
	free(cfg.libpath);
	free(cfg.autorun);
}

EP3_INTERNAL void test_CFG_Executable_Parse(void) {
	CFG_EXE_T cfg = { 0 };

	const char *test_01 = "";
	ASSERT_EQ_INT(STATUS_CFG_FAIL_ARGS_NULL, CFG_Executable_Parse(NULL, test_01));
	ASSERT_EQ_INT(STATUS_CFG_FAIL_ARGS_EMPTY, CFG_Executable_Parse(&cfg, test_01));

	const char *test_02 = "addr_load \r\n";
	ASSERT_EQ_INT(STATUS_CFG_FAIL_PARSE_LOAD_ADDR_NULL, CFG_Executable_Parse(&cfg, test_02));

	const char *test_03 = "addr_save \r\n";
	ASSERT_EQ_INT(STATUS_CFG_FAIL_PARSE_LOAD_ADDR_NULL, CFG_Executable_Parse(&cfg, test_03));

	const char *test_04 = "addr_bit \r\n";
	ASSERT_EQ_INT(STATUS_CFG_FAIL_PARSE_LOAD_ADDR_NULL, CFG_Executable_Parse(&cfg, test_04));

	const char *test_05 =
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
	ASSERT_EQ_INT(STATUS_CFG_OK_PARSE, CFG_Executable_Parse(&cfg, test_05));
	ASSERT_EQ_INT(0x03FC0000, cfg.addr_load);
	ASSERT_EQ_INT(1, cfg.addr_save);
	ASSERT_EQ_INT(1, cfg.addr_bit);

	const char *test_06 =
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
	ASSERT_EQ_INT(STATUS_CFG_OK_PARSE, CFG_Executable_Parse(&cfg, test_06));
	ASSERT_EQ_INT(0xA000A000, cfg.addr_load);
	ASSERT_EQ_INT(0, cfg.addr_save);
	ASSERT_EQ_INT(0, cfg.addr_bit);

	const char *test_07 =
		"# The address at which the executable code will be loaded.\r\n"
		"# Should be 4-byte aligned.\r\n"
		"\r\n"
	;
	ASSERT_EQ_INT(STATUS_CFG_FAIL_PARSE_LOAD_ADDR_NULL, CFG_Executable_Parse(&cfg, test_07));

	const char *test_08 =
		"# The address at which the executable code will be loaded.\r\n"
		"# Should be 4-byte aligned.\r\n"
		"addr_load 0xA000A000\r\n"
		"\r\n"
	;
	ASSERT_EQ_INT(STATUS_CFG_OK_PARSE, CFG_Executable_Parse(&cfg, test_08));
	ASSERT_EQ_INT(0xA000A000, cfg.addr_load);
	ASSERT_EQ_INT(0, cfg.addr_save);
	ASSERT_EQ_INT(0, cfg.addr_bit);

	const char *test_09 =
		"# The address at which the executable code will be loaded.\r\n"
		"# Should be 4-byte aligned.\r\n"
		"addr_load 0x03FC0000\r\n"
		"\r\n"
		"# Save (clone copy) original memory block from `addr_load` before loading.\r\n"
		"addr_save 1\r\n"
		"\r\n"
		"# Set address bit for Thumb architecture and other.\r\n"
		"addr_bit 1\r\n"
		"\r\n"
		"# Override default event base.\r\n"
		"ev_base 0xA0000000\r\n"
	;
	ASSERT_EQ_INT(STATUS_CFG_OK_PARSE, CFG_Executable_Parse(&cfg, test_09));
	ASSERT_EQ_INT(0x03FC0000, cfg.addr_load);
	ASSERT_EQ_INT(1, cfg.addr_save);
	ASSERT_EQ_INT(1, cfg.addr_bit);
	ASSERT_EQ_INT(0xA0000000, cfg.ev_base);
}

EP3_INTERNAL void test_CFG_General_Load(void) {
	CFG_GEN_T cfg = { 0 };

	ASSERT_EQ_INT(STATUS_CFG_FAIL_ARGS_NULL, CFG_General_Load(NULL, NULL));

	ASSERT_EQ_INT(STATUS_FST_FAIL_ARGS_EMPTY, CFG_General_Load(&cfg, NULL));
	ASSERT_EQ_INT(STATUS_FST_FAIL_ARGS_EMPTY, CFG_General_Load(&cfg, ""));
	ASSERT_EQ_INT(STATUS_FST_FAIL_FILE_TOO_SMALL_OR_NOT_EXIST, CFG_General_Load(&cfg, " "));
	ASSERT_EQ_INT(STATUS_FST_FAIL_FILE_TOO_SMALL_OR_NOT_EXIST, CFG_General_Load(&cfg, "not_found.cfg"));
	ASSERT_EQ_INT(STATUS_FST_FAIL_FILE_TOO_SMALL_OR_NOT_EXIST, CFG_General_Load(&cfg, "ep3_small.cfg"));

	ASSERT_EQ_INT(STATUS_CFG_OK, CFG_General_Load(&cfg, EP3_ELF_LDR_CFG_NAME));
	free(cfg.libpath);
	free(cfg.autorun);
	ASSERT_EQ_INT(STATUS_CFG_OK, CFG_General_Load(&cfg, "ep3_crlf.cfg"));
	free(cfg.libpath);
	free(cfg.autorun);
	ASSERT_EQ_INT(STATUS_CFG_OK, CFG_General_Load(&cfg, "ep3_no_lf.cfg"));
	free(cfg.libpath);
	free(cfg.autorun);
	ASSERT_EQ_INT(STATUS_CFG_OK, CFG_General_Load(&cfg, "ep3_no_crlf.cfg"));
	free(cfg.libpath);
	free(cfg.autorun);
}

EP3_INTERNAL void test_CFG_General_Init(void) {
	CFG_GEN_T *cfg = NULL;

	ASSERT_EQ_INT(STATUS_CFG_FAIL_ARGS_NULL, CFG_General_Init(NULL, NULL));
	ASSERT_NULL(cfg);

	ASSERT_EQ_INT(STATUS_FST_FAIL_ARGS_EMPTY, CFG_General_Init(&cfg, NULL));
	ASSERT_NULL(cfg);
	ASSERT_EQ_INT(STATUS_FST_FAIL_ARGS_EMPTY, CFG_General_Init(&cfg, ""));
	ASSERT_NULL(cfg);

	ASSERT_EQ_INT(STATUS_CFG_OK, CFG_General_Init(&cfg, EP3_ELF_LDR_CFG_NAME));
	free(cfg->libpath);
	free(cfg->autorun);
	free(cfg);
}

EP3_INTERNAL void test_CFG_Executable_Load(void) {
	CFG_EXE_T cfg = { 0 };

	ASSERT_EQ_INT(STATUS_CFG_FAIL_ARGS_NULL, CFG_Executable_Load(NULL, NULL));
	ASSERT_EQ_INT(STATUS_CFG_FAIL_ARGS_EMPTY, CFG_Executable_Load(&cfg, NULL));
	ASSERT_EQ_INT(STATUS_CFG_FAIL_ARGS_EMPTY, CFG_Executable_Load(&cfg, L""));

	ASSERT_EQ_INT(STATUS_CFG_FAIL_ARGS_WRONG, CFG_Executable_Load(
		&cfg,
		L"aaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaa"
		L"aaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaa"
		L"aaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaa"
		L"aaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaa"
	));
	ASSERT_EQ_INT(STATUS_FST_FAIL_FILE_TOO_SMALL_OR_NOT_EXIST, CFG_Executable_Load(&cfg, L" "));
	ASSERT_EQ_INT(STATUS_FST_FAIL_FILE_TOO_SMALL_OR_NOT_EXIST, CFG_Executable_Load(&cfg, L"not_found.elf"));
	ASSERT_EQ_INT(STATUS_FST_FAIL_FILE_TOO_SMALL_OR_NOT_EXIST, CFG_Executable_Load(&cfg, L"hello_small.elf"));

	ASSERT_EQ_INT(STATUS_CFG_OK, CFG_Executable_Load(&cfg, L"hello.elf"));
	ASSERT_EQ_INT(STATUS_CFG_OK, CFG_Executable_Load(&cfg, L"hello_crlf.elf"));
	ASSERT_EQ_INT(STATUS_CFG_OK, CFG_Executable_Load(&cfg, L"hello_no_lf.elf"));
	ASSERT_EQ_INT(STATUS_CFG_OK, CFG_Executable_Load(&cfg, L"hello_no_crlf.elf"));
}

EP3_INTERNAL void test_CFG_Make_Config_Path(void) {
	WCHAR cfg[BSG_MAX_FILE_PATH_LENGTH] = { UNICODE_NULL };
	ASSERT_EQ_INT(STATUS_CFG_FAIL_ARGS_NULL, CFG_Make_Config_Path(NULL, NULL, NULL));
	ASSERT_EQ_INT(STATUS_CFG_FAIL_ARGS_EMPTY, CFG_Make_Config_Path(cfg, NULL, NULL));
	ASSERT_EQ_INT(STATUS_CFG_FAIL_ARGS_EMPTY, CFG_Make_Config_Path(cfg, L"", NULL));
	ASSERT_EQ_INT(STATUS_CFG_FAIL_ARGS_WRONG, CFG_Make_Config_Path(cfg, L"test", NULL));
	ASSERT_EQ_INT(STATUS_CFG_FAIL_ARGS_WRONG, CFG_Make_Config_Path(cfg, L"test", L""));
	ASSERT_EQ_INT(STATUS_CFG_FAIL_ARGS_WRONG, CFG_Make_Config_Path(cfg, L"test", L"cfb"));
	ASSERT_EQ_INT(STATUS_CFG_OK, CFG_Make_Config_Path(cfg, L"test.elf", L"cfb"));
	ASSERT_EQ_INT(L'.', cfg[4]);
	ASSERT_EQ_INT(L'c', cfg[5]);
	ASSERT_EQ_INT(L'f', cfg[6]);
	ASSERT_EQ_INT(L'b', cfg[7]);
	ASSERT_EQ_INT(STATUS_CFG_OK, CFG_Make_Config_Path(cfg, L"test.ldr", L"cfb"));
	ASSERT_EQ_INT(L'.', cfg[4]);
	ASSERT_EQ_INT(L'c', cfg[5]);
	ASSERT_EQ_INT(L'f', cfg[6]);
	ASSERT_EQ_INT(L'b', cfg[7]);
}

EP3_INTERNAL void test_EP3_API_CFG_BIN_Save(void) {
	LOAD_ARGS_T args;
	args.fpath[0] = UNICODE_NULL;
	args.wargs[0] = UNICODE_NULL;
	args.load_addr = (ADDR) 0xAABBCCDDUL;
	args.save_addr = (ADDR) 0xEEFF0011UL;
	args.load_size = 1024;
	args.load_mode = LOAD_MODE_NONE;
	args.bit_addr = TRUE;
	args.register_it = FALSE;
	args.min_size = FS_FILE_SIZE_TOO_SMALL;
	args.max_size = CFG_MAX_FILE_SIZE;

	ASSERT_EQ_INT(STATUS_CFG_FAIL_ARGS_NULL, EP3_API_CFG_BIN_Save(NULL, 0UL, NULL));
	ASSERT_EQ_INT(STATUS_CFG_FAIL_ARGS_WRONG, EP3_API_CFG_BIN_Save((void *) &args, 0UL, NULL));

	ASSERT_EQ_INT(STATUS_CFG_OK, EP3_API_CFG_BIN_Save((const void *) &args, sizeof(LOAD_ARGS_T), L"test_1.elf"));
	ASSERT_EQ_INT(STATUS_CFG_OK, EP3_API_CFG_BIN_Save((const void *) &args, sizeof(LOAD_ARGS_T), L"test_2.ldr"));
}

EP3_INTERNAL void test_EP3_API_CFG_BIN_Load(void) {
	LOAD_ARGS_T args = { 0 };

	ASSERT_EQ_INT(STATUS_CFG_FAIL_ARGS_NULL, EP3_API_CFG_BIN_Load(NULL, 0UL, NULL));
	ASSERT_EQ_INT(STATUS_CFG_FAIL_ARGS_WRONG, EP3_API_CFG_BIN_Load((void *) &args, 0UL, NULL));

	ASSERT_EQ_INT(STATUS_CFG_OK, EP3_API_CFG_BIN_Load(&args, sizeof(LOAD_ARGS_T), L"test_1.elf"));
	ASSERT_EQ_INT(UNICODE_NULL, args.fpath[0]);
	ASSERT_EQ_INT(UNICODE_NULL, args.wargs[0]);
	ASSERT_EQ_INT((ADDR) 0xAABBCCDDUL, args.load_addr);
	ASSERT_EQ_INT((ADDR) 0xEEFF0011UL, args.save_addr);
	ASSERT_EQ_INT(1024, args.load_size);
	ASSERT_EQ_INT(LOAD_MODE_NONE, args.load_mode);
	ASSERT_TRUE(args.bit_addr);
	ASSERT_FALSE(args.register_it);
	ASSERT_EQ_INT(CFG_MAX_FILE_SIZE, args.max_size);

	ASSERT_EQ_INT(STATUS_CFG_OK, EP3_API_CFG_BIN_Load(&args, sizeof(LOAD_ARGS_T), L"test_2.ldr"));
	ASSERT_EQ_INT(UNICODE_NULL, args.fpath[0]);
	ASSERT_EQ_INT(UNICODE_NULL, args.wargs[0]);
	ASSERT_EQ_INT((ADDR) 0xAABBCCDDUL, args.load_addr);
	ASSERT_EQ_INT((ADDR) 0xEEFF0011UL, args.save_addr);
	ASSERT_EQ_INT(1024, args.load_size);
	ASSERT_EQ_INT(LOAD_MODE_NONE, args.load_mode);
	ASSERT_TRUE(args.bit_addr);
	ASSERT_FALSE(args.register_it);
	ASSERT_EQ_INT(CFG_MAX_FILE_SIZE, args.max_size);

	ASSERT_EQ_INT(DL_FS_RESULT_SUCCESS, DL_FsDeleteFile(L"test_1.cfb", DL_FS_OWNER_RESERVED));
	ASSERT_EQ_INT(DL_FS_RESULT_SUCCESS, DL_FsDeleteFile(L"test_2.cfb", DL_FS_OWNER_RESERVED));
}

EP3_INTERNAL void test_CFG_Parse_Option_Line(void) {
	UINT32 dec_val = 0;
	UINT32 hex_val = 0;
	char str_val[CFG_TOKEN_STR_MAX_LENGTH] = { ASCII_NULL };

	CFG_OPT_T opts[3] = {
		{ .name = "dec_opt", .value = &dec_val, .size = sizeof(UINT32),  .type = CFG_VAL_DEC },
		{ .name = "hex_opt", .value = &hex_val, .size = sizeof(UINT32),  .type = CFG_VAL_HEX },
		{ .name = "str_opt", .value = str_val,  .size = sizeof(str_val), .type = CFG_VAL_STR },
	};

	CFG_Parse_Option_Line(opts, 3, "dec_opt 12345\n");
	ASSERT_EQ_INT(12345, dec_val);

	CFG_Parse_Option_Line(opts, 3, "\thex_opt   0xDEADBEEF\r\n");
	ASSERT_EQ_INT(0xDEADBEEF, hex_val);

	CFG_Parse_Option_Line(opts, 3, "str_opt   hello moto world  \n");
	ASSERT_EQ_STR("hello moto world  ", str_val);

	/* Partial name prefix should not match "dec_opt". */
	dec_val = 777;
	CFG_Parse_Option_Line(opts, 3, "dec 999\n");
	ASSERT_EQ_INT(777, dec_val);

	/* Empty or whitespace-only line should be safely ignored. */
	CFG_Parse_Option_Line(opts, 3, "   \t\r\n");
	ASSERT_EQ_INT(777, dec_val);
}

EP3_INTERNAL void test_CFG_Format_Option_Line(void) {
	char buf[CFG_MAX_FILE_SIZE] = { ASCII_NULL };
	SIZE_T pos = 0;

	UINT32 dec_val = 400423;
	UINT32 hex_val = 0xAABBCCDDUL;
	char str_val[16] = "hello moto";

	const CFG_OPT_T dec_opt = { .name = "dec_opt", .value = &dec_val, .size = sizeof(UINT32),  .type = CFG_VAL_DEC };
	const CFG_OPT_T hex_opt = { .name = "hex_opt", .value = &hex_val, .size = sizeof(UINT32),  .type = CFG_VAL_HEX };
	const CFG_OPT_T str_opt = { .name = "str_opt", .value = str_val,  .size = sizeof(str_val), .type = CFG_VAL_STR };

	ASSERT_EQ_INT(STATUS_CFG_FAIL_ARGS_NULL, CFG_Format_Option_Line(NULL, sizeof(buf), &pos, &dec_opt));
	ASSERT_EQ_INT(STATUS_CFG_FAIL_ARGS_NULL, CFG_Format_Option_Line(buf, sizeof(buf), NULL, &dec_opt));

	const CFG_OPT_T bad_size_opt = { "dec_opt", &dec_val, sizeof(UINT8), CFG_VAL_DEC };
	ASSERT_EQ_INT(STATUS_CFG_FAIL_SIZE, CFG_Format_Option_Line(buf, sizeof(buf), &pos, &bad_size_opt));

	const CFG_OPT_T bad_type_opt = { "unk_opt", &dec_val, sizeof(UINT32), 0xFF };
	ASSERT_EQ_INT(STATUS_CFG_FAIL_VALUE_UNKNOWN, CFG_Format_Option_Line(buf, sizeof(buf), &pos, &bad_type_opt));

	ASSERT_EQ_INT(STATUS_CFG_OK, CFG_Format_Option_Line(buf, sizeof(buf), &pos, &dec_opt));
	ASSERT_EQ_STR("dec_opt 400423\n", buf);

	ASSERT_EQ_INT(STATUS_CFG_OK, CFG_Format_Option_Line(buf, sizeof(buf), &pos, &hex_opt));
	ASSERT_EQ_STR("dec_opt 400423\nhex_opt 0xAABBCCDD\n", buf);

	ASSERT_EQ_INT(STATUS_CFG_OK, CFG_Format_Option_Line(buf, sizeof(buf), &pos, &str_opt));
	ASSERT_EQ_STR("dec_opt 400423\nhex_opt 0xAABBCCDD\nstr_opt hello moto\n", buf);

	/* Tight capacity check to verify buffer overflow detection. */
	SIZE_T tiny_pos = 0;
	char tiny_buf[8] = { ASCII_NULL };
	ASSERT_EQ_INT(STATUS_CFG_FAIL_SIZE, CFG_Format_Option_Line(tiny_buf, sizeof(tiny_buf), &tiny_pos, &dec_opt));
}

EP3_INTERNAL void test_EP3_API_CFG_TXT_Save(void) {
	CFG_OPT_T opts[3] = { 0 };

	ASSERT_EQ_INT(STATUS_CFG_FAIL_ARGS_NULL, EP3_API_CFG_TXT_Save(NULL, 0UL, NULL));
	ASSERT_EQ_INT(STATUS_CFG_FAIL_ARGS_WRONG, EP3_API_CFG_TXT_Save(opts, 0UL, NULL));
	ASSERT_EQ_INT(STATUS_CFG_FAIL_ARGS_WRONG, EP3_API_CFG_TXT_Save(opts, CFG_TEXT_OPTIONS_MAX_COUNT + 1, NULL));

	UINT32 dec_var = 400423;
	UINT32 hex_var = 0xAABBCCDDUL;
	const char *str_var = "hello moto";

	opts[0].name = "dec_var";
	opts[0].value = &dec_var;
	opts[0].size = sizeof(UINT32);
	opts[0].type = CFG_VAL_DEC;

	opts[1].name = "hex_var";
	opts[1].value = &hex_var;
	opts[1].size = sizeof(UINT32);
	opts[1].type = CFG_VAL_HEX;

	opts[2].name = "str_var";
	opts[2].value = (void *) str_var;
	opts[2].size = strlen(str_var) + 1;
	opts[2].type = CFG_VAL_STR;

	ASSERT_EQ_INT(STATUS_CFG_OK, EP3_API_CFG_TXT_Save(opts, 3, L"cfg_txt.elf"));
}

EP3_INTERNAL void test_EP3_API_CFG_TXT_Load(void) {
	CFG_OPT_T opts[3] = { 0 };

	ASSERT_EQ_INT(STATUS_CFG_FAIL_ARGS_NULL, EP3_API_CFG_TXT_Load(NULL, 0UL, NULL));
	ASSERT_EQ_INT(STATUS_CFG_FAIL_ARGS_WRONG, EP3_API_CFG_TXT_Load(opts, 0UL, NULL));
	ASSERT_EQ_INT(STATUS_CFG_FAIL_ARGS_WRONG, EP3_API_CFG_TXT_Load(opts, CFG_TEXT_OPTIONS_MAX_COUNT + 1, NULL));

	UINT32 dec_var;
	UINT32 hex_var;
	char str_var[11];

	opts[0].name = "dec_var";
	opts[0].value = &dec_var;
	opts[0].size = sizeof(UINT32);
	opts[0].type = CFG_VAL_DEC;

	opts[1].name = "hex_var";
	opts[1].value = &hex_var;
	opts[1].size = sizeof(UINT32);
	opts[1].type = CFG_VAL_HEX;

	opts[2].name = "str_var";
	opts[2].value = (void *) str_var;
	opts[2].size = 11;
	opts[2].type = CFG_VAL_STR;

	ASSERT_EQ_INT(STATUS_CFG_OK, EP3_API_CFG_TXT_Load(opts, 3, L"cfg_txt.elf"));

	ASSERT_EQ_INT(400423, dec_var);
	ASSERT_EQ_INT(0xAABBCCDDUL, hex_var);
	ASSERT_EQ_STR("hello moto", str_var);

	ASSERT_EQ_INT(DL_FS_RESULT_SUCCESS, DL_FsDeleteFile(L"cfg_txt.cft", DL_FS_OWNER_RESERVED));

	memset(opts, 0, sizeof(CFG_OPT_T) * 3);

	opts[0].name = "int_opt";
	opts[0].value = &dec_var;
	opts[0].size = sizeof(UINT32);
	opts[0].type = CFG_VAL_DEC;

	opts[1].name = "str_opt";
	opts[1].value = (void *) str_var;
	opts[1].size = 256;
	opts[1].type = CFG_VAL_STR;

	opts[2].name = "hex_opt";
	opts[2].value = &hex_var;
	opts[2].size = sizeof(UINT32);
	opts[2].type = CFG_VAL_HEX;

	ASSERT_EQ_INT(STATUS_CFG_OK, EP3_API_CFG_TXT_Load(opts, 3, L"txt.elf"));

	ASSERT_EQ_INT(99999999, dec_var);
	ASSERT_EQ_INT(0xDEADBEEFUL, hex_var);
	ASSERT_EQ_STR("motorola", str_var);

	memset(opts, 0, sizeof(CFG_OPT_T) * 3);

	opts[0].name = "int_opt";
	opts[0].value = &dec_var;
	opts[0].size = sizeof(UINT32);
	opts[0].type = CFG_VAL_DEC;

	opts[1].name = "str_opt";
	opts[1].value = (void *) str_var;
	opts[1].size = 256;
	opts[1].type = CFG_VAL_STR;

	opts[2].name = "hex_opt";
	opts[2].value = &hex_var;
	opts[2].size = sizeof(UINT32);
	opts[2].type = CFG_VAL_HEX;

	ASSERT_EQ_INT(STATUS_CFG_OK, EP3_API_CFG_TXT_Load(opts, 3, L"txt_no_lf.elf"));

	ASSERT_EQ_INT(99999999, dec_var);
	ASSERT_EQ_INT(0xDEADBEEFUL, hex_var);
	ASSERT_EQ_STR("hello moto", str_var);

	memset(opts, 0, sizeof(CFG_OPT_T) * 3);

	opts[0].name = "int_opt";
	opts[0].value = &dec_var;
	opts[0].size = sizeof(UINT32);
	opts[0].type = CFG_VAL_DEC;

	opts[1].name = "str_opt";
	opts[1].value = (void *) str_var;
	opts[1].size = 256;
	opts[1].type = CFG_VAL_STR;

	opts[2].name = "hex_opt";
	opts[2].value = &hex_var;
	opts[2].size = sizeof(UINT32);
	opts[2].type = CFG_VAL_HEX;

	ASSERT_EQ_INT(STATUS_CFG_OK, EP3_API_CFG_TXT_Load(opts, 3, L"txt_crlf.elf"));

	ASSERT_EQ_INT(99999999, dec_var);
	ASSERT_EQ_INT(0xDEADBEEFUL, hex_var);
	ASSERT_EQ_STR("hello moto", str_var);

	memset(opts, 0, sizeof(CFG_OPT_T) * 3);

	opts[0].name = "int_opt";
	opts[0].value = &dec_var;
	opts[0].size = sizeof(UINT32);
	opts[0].type = CFG_VAL_DEC;

	opts[1].name = "str_opt";
	opts[1].value = (void *) str_var;
	opts[1].size = 256;
	opts[1].type = CFG_VAL_STR;

	opts[2].name = "hex_opt";
	opts[2].value = &hex_var;
	opts[2].size = sizeof(UINT32);
	opts[2].type = CFG_VAL_HEX;

	ASSERT_EQ_INT(STATUS_CFG_OK, EP3_API_CFG_TXT_Load(opts, 3, L"txt_no_crlf.elf"));

	ASSERT_EQ_INT(99999999, dec_var);
	ASSERT_EQ_INT(0xDEADBEEFUL, hex_var);
	ASSERT_EQ_STR("hello moto", str_var);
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

	RUN_TEST(test_CFG_General_Init);
	RUN_TEST(test_CFG_Executable_Load);

	RUN_TEST(test_CFG_Make_Config_Path);
	RUN_TEST(test_EP3_API_CFG_BIN_Save);
	RUN_TEST(test_EP3_API_CFG_BIN_Load);

	RUN_TEST(test_CFG_Parse_Option_Line);
	RUN_TEST(test_CFG_Format_Option_Line);
	RUN_TEST(test_EP3_API_CFG_TXT_Save);
	RUN_TEST(test_EP3_API_CFG_TXT_Load);
}

int main(void) {
	test_P2K_EP3_CFG_Config();
	return RESULT_OK;
}
