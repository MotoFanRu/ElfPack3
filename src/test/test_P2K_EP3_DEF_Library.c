#include <P2K_SDK_Base.h>
#include <P2K_Hash_Portable.h>

#include <P2K_EP3_Test.h>

#include <P2K_EP3_Base.h>
#include <P2K_EP3_DEF_Library.h>

EP3_INTERNAL void test_Check_PFW(void) {
	ASSERT_FALSE(Check_PFW("# PFW \n"));
	ASSERT_FALSE(Check_PFW("# PFW \r\n"));
	ASSERT_FALSE(Check_PFW("# PFW WRONG\n"));
	ASSERT_FALSE(Check_PFW("# PFW WRONG\r\n"));
	ASSERT_FALSE(Check_PFW("# PFW _WRONG\n"));
	ASSERT_FALSE(Check_PFW("# PFW _WRONG\r\n"));
	ASSERT_FALSE(Check_PFW("# PFW WRONG_DATA\n"));
	ASSERT_FALSE(Check_PFW("# PFW WRONG_DATA\r\n"));
	ASSERT_FALSE(Check_PFW("# PFW C330_WRONG\n"));
	ASSERT_FALSE(Check_PFW("# PFW C330_WRONG\r\n"));
	ASSERT_FALSE(Check_PFW("# PFW WRONG_TA02_G_06.03.25R\n"));
	ASSERT_FALSE(Check_PFW("# PFW WRONG_TA02_G_06.03.25R\r\n"));

	ASSERT_FALSE(
		Check_PFW("# PFW C330_TA02_G_06.03.25R_long_long_long_long_long_long_long_long_long_long_lon\n")
	);
	ASSERT_FALSE(
		Check_PFW("# PFW C330_TA02_G_06.03.25R_long_long_long_long_long_long_long_long_long_long_lon\r\n")
	);
	ASSERT_FALSE(
		Check_PFW("# PFW C330_TA02_G_06.03.25R_long_long_long_long_long_long_long_long_long_long_long_lon\n")
	);
	ASSERT_FALSE(
		Check_PFW("# PFW C330_TA02_G_06.03.25R_long_long_long_long_long_long_long_long_long_long_long_lon\r\n")
	);

	ASSERT_TRUE(Check_PFW("# PFW C330_TA02_G_06.03.25R\n"));
	ASSERT_TRUE(Check_PFW("# PFW C330_TA02_G_06.03.25R\r\n"));
}

EP3_INTERNAL void test_Check_VER(void) {
	ASSERT_FALSE(Check_VER("# VER \n"));
	ASSERT_FALSE(Check_VER("# VER \r\n"));
	ASSERT_FALSE(Check_VER("# VER WRONG\n"));
	ASSERT_FALSE(Check_VER("# VER WRONG\r\n"));
	ASSERT_FALSE(Check_VER("# VER _WRONG\n"));
	ASSERT_FALSE(Check_VER("# VER _WRONG\r\n"));
	ASSERT_FALSE(Check_VER("# VER WRONG_DATA\n"));
	ASSERT_FALSE(Check_VER("# VER WRONG_DATA\r\n"));
	ASSERT_FALSE(Check_VER("# VER WRN_15-Nov-2025\n"));
	ASSERT_FALSE(Check_VER("# VER WRN_15-Nov-2025\r\n"));
	ASSERT_FALSE(Check_VER("# VER 15-Nov-2025\n"));
	ASSERT_FALSE(Check_VER("# VER 15-Nov-2025\r\n"));
	ASSERT_FALSE(Check_VER("# VER 15-Nov-2025_\n"));
	ASSERT_FALSE(Check_VER("# VER 15-Nov-2025_\r\n"));
	ASSERT_FALSE(Check_VER("# VER EP3_15-Nov-20256\n"));
	ASSERT_FALSE(Check_VER("# VER EP3_15-Nov-20256\r\n"));
	ASSERT_FALSE(Check_VER("# VER EP3_15-Nov-20256_long\n"));
	ASSERT_FALSE(Check_VER("# VER EP3_15-Nov-20256_long\r\n"));
	ASSERT_TRUE(Check_VER("# VER EP3_SOMETEXT\n"));
	ASSERT_TRUE(Check_VER("# VER EP3_SOMETEXT\r\n"));
	ASSERT_TRUE(Check_VER("# VER EP3_SOME_TEXT\n"));
	ASSERT_TRUE(Check_VER("# VER EP3_SOME_TEXT\r\n"));
	ASSERT_TRUE(Check_VER("# VER EP3_15-Nov-2025\n"));
	ASSERT_TRUE(Check_VER("# VER EP3_15-Nov-2025\r\n"));
}

EP3_INTERNAL void test_Check_CPU(void) {
	ASSERT_FALSE(Check_CPU("# CPU \n"));
	ASSERT_FALSE(Check_CPU("# CPU \r\n"));
	ASSERT_FALSE(Check_CPU("# CPU NONE\n"));
	ASSERT_FALSE(Check_CPU("# CPU NONE\r\n"));
	ASSERT_FALSE(Check_CPU("# CPU SOME_LONG_LONG_LONG\n"));
	ASSERT_FALSE(Check_CPU("# CPU SOME_LONG_LONG_LONG\r\n"));
	ASSERT_TRUE(Check_CPU("# CPU SOME\n"));
	ASSERT_TRUE(Check_CPU("# CPU SOME\r\n"));
	ASSERT_TRUE(Check_CPU("# CPU SOMETEXT\n"));
	ASSERT_TRUE(Check_CPU("# CPU SOMETEXT\r\n"));
	ASSERT_TRUE(Check_CPU("# CPU SOME_TEXT\n"));
	ASSERT_TRUE(Check_CPU("# CPU SOME_TEXT\r\n"));
}

EP3_INTERNAL void test_Parse_Symbol(void) {
	DEF_LIB_SYM_T sym;

	ASSERT_EQ_INT(STATUS_DEF_FAIL_ARGS_NULL, Parse_Symbol(NULL, "\n"));
	ASSERT_EQ_INT(STATUS_DEF_FAIL_ARGS_WRONG, Parse_Symbol(&sym, "\n"));
	ASSERT_EQ_INT(STATUS_DEF_FAIL_ARGS_WRONG, Parse_Symbol(&sym, "\r\n"));
	ASSERT_EQ_INT(STATUS_DEF_FAIL_ARGS_WRONG, Parse_Symbol(&sym, "# SYM \n"));
	ASSERT_EQ_INT(STATUS_DEF_FAIL_ARGS_WRONG, Parse_Symbol(&sym, "# SYM \r\n"));
	ASSERT_EQ_INT(STATUS_DEF_FAIL_ARGS_WRONG, Parse_Symbol(&sym, "# SYMBOL \n"));
	ASSERT_EQ_INT(STATUS_DEF_FAIL_ARGS_WRONG, Parse_Symbol(&sym, "# SYMBOL \r\n"));
	ASSERT_EQ_INT(STATUS_DEF_FAIL_ARGS_WRONG, Parse_Symbol(&sym, "SYM \n"));
	ASSERT_EQ_INT(STATUS_DEF_FAIL_ARGS_WRONG, Parse_Symbol(&sym, "SYM \r\n"));
	ASSERT_EQ_INT(STATUS_DEF_FAIL_ARGS_WRONG, Parse_Symbol(&sym, "SYMBOL \n"));
	ASSERT_EQ_INT(STATUS_DEF_FAIL_ARGS_WRONG, Parse_Symbol(&sym, "SYMBOL \r\n"));
	ASSERT_EQ_INT(STATUS_DEF_FAIL_ARGS_WRONG, Parse_Symbol(&sym, "0x \n"));
	ASSERT_EQ_INT(STATUS_DEF_FAIL_ARGS_WRONG, Parse_Symbol(&sym, "0x \r\n"));
	ASSERT_EQ_INT(STATUS_DEF_FAIL_ARGS_WRONG, Parse_Symbol(&sym, "0X \n"));
	ASSERT_EQ_INT(STATUS_DEF_FAIL_ARGS_WRONG, Parse_Symbol(&sym, "0X \r\n"));
	ASSERT_EQ_INT(STATUS_DEF_FAIL_ARGS_WRONG, Parse_Symbol(&sym, "0x00000000\n"));
	ASSERT_EQ_INT(STATUS_DEF_FAIL_ARGS_WRONG, Parse_Symbol(&sym, "0x00000000\r\n"));
	ASSERT_EQ_INT(STATUS_DEF_FAIL_ARGS_WRONG, Parse_Symbol(&sym, "0X00000000\n"));
	ASSERT_EQ_INT(STATUS_DEF_FAIL_ARGS_WRONG, Parse_Symbol(&sym, "0X00000000\r\n"));
	ASSERT_EQ_INT(STATUS_DEF_FAIL_ARGS_WRONG, Parse_Symbol(&sym, "0x00000000 \n"));
	ASSERT_EQ_INT(STATUS_DEF_FAIL_ARGS_WRONG, Parse_Symbol(&sym, "0x00000000 \r\n"));
	ASSERT_EQ_INT(STATUS_DEF_FAIL_ARGS_WRONG, Parse_Symbol(&sym, "0X00000000 \n"));
	ASSERT_EQ_INT(STATUS_DEF_FAIL_ARGS_WRONG, Parse_Symbol(&sym, "0X00000000 \r\n"));
	ASSERT_EQ_INT(STATUS_DEF_FAIL_ARGS_WRONG, Parse_Symbol(&sym, " 0x00000000 A\n"));
	ASSERT_EQ_INT(STATUS_DEF_FAIL_ARGS_WRONG, Parse_Symbol(&sym, "0x00000000 A\r\n"));
	ASSERT_EQ_INT(STATUS_DEF_FAIL_ARGS_WRONG, Parse_Symbol(&sym, "0X00000000 A\n"));
	ASSERT_EQ_INT(STATUS_DEF_FAIL_ARGS_WRONG, Parse_Symbol(&sym, "0X00000000 A\r\n"));
	ASSERT_EQ_INT(STATUS_DEF_FAIL_ARGS_WRONG, Parse_Symbol(&sym, "0x00000000 T\n"));
	ASSERT_EQ_INT(STATUS_DEF_FAIL_ARGS_WRONG, Parse_Symbol(&sym, "0x00000000 T\r\n"));
	ASSERT_EQ_INT(STATUS_DEF_FAIL_ARGS_WRONG, Parse_Symbol(&sym, "0X00000000 T\n"));
	ASSERT_EQ_INT(STATUS_DEF_FAIL_ARGS_WRONG, Parse_Symbol(&sym, "0X00000000 T\r\n"));
	ASSERT_EQ_INT(STATUS_DEF_FAIL_ARGS_WRONG, Parse_Symbol(&sym, "0x00000000 D\n"));
	ASSERT_EQ_INT(STATUS_DEF_FAIL_ARGS_WRONG, Parse_Symbol(&sym, "0x00000000 D\r\n"));
	ASSERT_EQ_INT(STATUS_DEF_FAIL_ARGS_WRONG, Parse_Symbol(&sym, "0X00000000 D\n"));
	ASSERT_EQ_INT(STATUS_DEF_FAIL_ARGS_WRONG, Parse_Symbol(&sym, "0X00000000 D\r\n"));
	ASSERT_EQ_INT(STATUS_DEF_FAIL_ARGS_WRONG, Parse_Symbol(&sym, "0x00000000 C\n"));
	ASSERT_EQ_INT(STATUS_DEF_FAIL_ARGS_WRONG, Parse_Symbol(&sym, "0x00000000 C\r\n"));
	ASSERT_EQ_INT(STATUS_DEF_FAIL_ARGS_WRONG, Parse_Symbol(&sym, "0X00000000 C\n"));
	ASSERT_EQ_INT(STATUS_DEF_FAIL_ARGS_WRONG, Parse_Symbol(&sym, "0X00000000 C\r\n"));
	ASSERT_EQ_INT(STATUS_DEF_FAIL_ARGS_WRONG, Parse_Symbol(&sym, "0x00000000 M\n"));
	ASSERT_EQ_INT(STATUS_DEF_FAIL_ARGS_WRONG, Parse_Symbol(&sym, "0x00000000 M\r\n"));
	ASSERT_EQ_INT(STATUS_DEF_FAIL_ARGS_WRONG, Parse_Symbol(&sym, "0X00000000 M\n"));
	ASSERT_EQ_INT(STATUS_DEF_FAIL_ARGS_WRONG, Parse_Symbol(&sym, "0X00000000 M\r\n"));
	ASSERT_EQ_INT(STATUS_DEF_FAIL_ARGS_WRONG, Parse_Symbol(&sym, "0x00000000 A \n"));
	ASSERT_EQ_INT(STATUS_DEF_FAIL_ARGS_WRONG, Parse_Symbol(&sym, "0x00000000 A \r\n"));

	ASSERT_EQ_INT(STATUS_DEF_FAIL_ARGS_WRONG, Parse_Symbol(
		&sym, "0x00000000 A Func_Long_Name_Long_Name_Long_Name_Long_Name_Long_Name_Long_Name_Long_Name_Long_\n"
	));
	ASSERT_EQ_INT(STATUS_DEF_FAIL_ARGS_WRONG, Parse_Symbol(
		&sym, "0x00000000 A Func_Long_Name_Long_Name_Long_Name_Long_Name_Long_Name_Long_Name_Long_Name_Long_\r\n"
	));
	ASSERT_EQ_INT(STATUS_DEF_FAIL_ARGS_WRONG, Parse_Symbol(
		&sym, "0X00000000 A Func_Long_Name_Long_Name_Long_Name_Long_Name_Long_Name_Long_Name_Long_Name_Long_\n"
	));
	ASSERT_EQ_INT(STATUS_DEF_FAIL_ARGS_WRONG, Parse_Symbol(
		&sym, "0X00000000 A Func_Long_Name_Long_Name_Long_Name_Long_Name_Long_Name_Long_Name_Long_Name_Long_\r\n"
	));

	ASSERT_EQ_INT(STATUS_DEF_FAIL_PARSE_SYM_FORMAT, Parse_Symbol(&sym, "0x00000000 AAFunc\n"));
	ASSERT_EQ_INT(STATUS_DEF_FAIL_PARSE_SYM_FORMAT, Parse_Symbol(&sym, "0x00000000 ABFunc\r\n"));
	ASSERT_EQ_INT(STATUS_DEF_OK_PARSE, Parse_Symbol(&sym, "0x01234567 A Func\n"));
	ASSERT_EQ_INT(STATUS_DEF_OK_PARSE, Parse_Symbol(&sym, "0x01234567 A Func\r\n"));
	ASSERT_EQ_INT(STATUS_DEF_OK_PARSE, Parse_Symbol(&sym, "0x89ABCDEF A Func\n"));
	ASSERT_EQ_INT(STATUS_DEF_OK_PARSE, Parse_Symbol(&sym, "0x89ABCDEF A Func\r\n"));
	ASSERT_EQ_INT(STATUS_DEF_OK_PARSE, Parse_Symbol(&sym, "0X01234567 A Func\n"));
	ASSERT_EQ_INT(STATUS_DEF_OK_PARSE, Parse_Symbol(&sym, "0X01234567 A Func\r\n"));
	ASSERT_EQ_INT(STATUS_DEF_OK_PARSE, Parse_Symbol(&sym, "0X89ABCDEF A Func\n"));
	ASSERT_EQ_INT(STATUS_DEF_OK_PARSE, Parse_Symbol(&sym, "0X89ABCDEF A Func\r\n"));

	ASSERT_EQ_INT(STATUS_DEF_OK_PARSE, Parse_Symbol(&sym, "0x01234567 A Func_Name\n"));
	ASSERT_EQ_INT(0x01234567, sym.addr);
	ASSERT_EQ_INT(0xFAB0E36B, sym.hash);
	ASSERT_EQ_INT(STATUS_DEF_OK_PARSE, Parse_Symbol(&sym, "0x01234567 A Func_Name\r\n"));
	ASSERT_EQ_INT(0x01234567, sym.addr);
	ASSERT_EQ_INT(0xFAB0E36B, sym.hash);
	ASSERT_EQ_INT(STATUS_DEF_OK_PARSE, Parse_Symbol(&sym, "0X01234567 A Func_Name\n"));
	ASSERT_EQ_INT(0x01234567, sym.addr);
	ASSERT_EQ_INT(0xFAB0E36B, sym.hash);
	ASSERT_EQ_INT(STATUS_DEF_OK_PARSE, Parse_Symbol(&sym, "0X01234567 A Func_Name\r\n"));
	ASSERT_EQ_INT(0x01234567, sym.addr);
	ASSERT_EQ_INT(0xFAB0E36B, sym.hash);

	ASSERT_EQ_INT(STATUS_DEF_OK_PARSE, Parse_Symbol(&sym, "0x89ABCDEF A Func_Name\n"));
	ASSERT_EQ_INT(0x89ABCDEF, sym.addr);
	ASSERT_EQ_INT(0xFAB0E36B, sym.hash);
	ASSERT_EQ_INT(STATUS_DEF_OK_PARSE, Parse_Symbol(&sym, "0x89ABCDEF A Func_Name\r\n"));
	ASSERT_EQ_INT(0x89ABCDEF, sym.addr);
	ASSERT_EQ_INT(0xFAB0E36B, sym.hash);
	ASSERT_EQ_INT(STATUS_DEF_OK_PARSE, Parse_Symbol(&sym, "0X89ABCDEF A Func_Name\n"));
	ASSERT_EQ_INT(0x89ABCDEF, sym.addr);
	ASSERT_EQ_INT(0xFAB0E36B, sym.hash);
	ASSERT_EQ_INT(STATUS_DEF_OK_PARSE, Parse_Symbol(&sym, "0X89ABCDEF A Func_Name\r\n"));
	ASSERT_EQ_INT(0x89ABCDEF, sym.addr);
	ASSERT_EQ_INT(0xFAB0E36B, sym.hash);

	/*
	 * EXL, 15-Nov-2026:
	 *
	 * Чтобы парсер был легковесным, корректность имени функции мы не проверяем.
	 * Поэтому у функций с пробелами тоже считаются хеши.
	 */
	ASSERT_EQ_INT(STATUS_DEF_OK_PARSE, Parse_Symbol(&sym, "0x01234567 A Func Name\n"));
	ASSERT_EQ_INT(STATUS_DEF_OK_PARSE, Parse_Symbol(&sym, "0x01234567 A Func Name\r\n"));

	/*
	 * EXL, 15-Nov-2026:
	 *
	 * Проверяем корректность особых типов: константы и Thumb-функции. Хеш
	 * у констант должен начинаться с 0xC0000000, а Thumb-функции должны
	 * иметь +1 к адресу (нечётный адрес).
	 */
	ASSERT_EQ_INT(STATUS_DEF_OK_PARSE, Parse_Symbol(&sym, "0x12345678 T Func_Name\n"));
	ASSERT_EQ_INT(0x12345679, sym.addr);
	ASSERT_EQ_INT(0xFAB0E36B, sym.hash);
	ASSERT_EQ_INT(STATUS_DEF_OK_PARSE, Parse_Symbol(&sym, "0x12345678 C Const_Name\r\n"));
	ASSERT_EQ_INT(0x12345678, sym.addr);
	ASSERT_EQ_INT(0xC772124A, sym.hash);
	ASSERT_EQ_INT(STATUS_DEF_OK_PARSE, Parse_Symbol(&sym, "0x12345678 D Const_Name\r\n"));
	ASSERT_EQ_INT(0x12345678, sym.addr);
	ASSERT_EQ_INT(0x1772124A, sym.hash);
}

EP3_INTERNAL void test_DEF_LIB_Sort_Check(void) {
	DEF_LIB_T def = { 0 };
	DEF_LIB_SYM_T lib_1[8] = { 0 };

	def.max = 8;
	def.lib = lib_1;
	ASSERT_EQ_INT(STATUS_DEF_FAIL_LIB_EMPTY, DEF_LIB_Sort_Check(&def));
	ASSERT_EQ_INT(0, def.cnt);

	Parse_Symbol(&lib_1[0], "0x42345678 A Func_Name_2\n");
	def.cnt = 1;
	ASSERT_EQ_INT(STATUS_DEF_OK, DEF_LIB_Sort_Check(&def));
	ASSERT_EQ_INT(0xAF3C14AA, lib_1[0].hash);
	ASSERT_EQ_INT(0x42345678, lib_1[0].addr);

	Parse_Symbol(&lib_1[1], "0x32345678 A Func_Name_1\n");
	def.cnt = 2;
	ASSERT_EQ_INT(STATUS_DEF_OK, DEF_LIB_Sort_Check(&def));
	ASSERT_EQ_INT(0xAE3C1317, lib_1[0].hash);
	ASSERT_EQ_INT(0x32345678, lib_1[0].addr);
	ASSERT_EQ_INT(0xAF3C14AA, lib_1[1].hash);
	ASSERT_EQ_INT(0x42345678, lib_1[1].addr);

	DEF_LIB_SYM_T lib_2[8] = { 0 };
	def.lib = lib_2;
	Parse_Symbol(&lib_2[0], "0x32345678 A Func_Name_1\n");
	Parse_Symbol(&lib_2[1], "0x12345678 T Func_Name_4\n");
	Parse_Symbol(&lib_2[2], "0x52345678 M Func_Name_5\n");
	Parse_Symbol(&lib_2[3], "0xA2345678 C Const_Name_4\n");
	Parse_Symbol(&lib_2[4], "0xB2345678 D Func_Name_6\n");
	def.cnt = 5;
	ASSERT_EQ_INT(0x32345678, lib_2[0].addr);
	ASSERT_EQ_INT(0xAE3C1317, lib_2[0].hash);
	ASSERT_EQ_INT(0x12345679, lib_2[1].addr);
	ASSERT_EQ_INT(0xA93C0B38, lib_2[1].hash);
	ASSERT_EQ_INT(0x52345678, lib_2[2].addr);
	ASSERT_EQ_INT(0xAA3C0CCB, lib_2[2].hash);
	ASSERT_EQ_INT(0xA2345678, lib_2[3].addr);
	ASSERT_EQ_INT(0xC891B1E1, lib_2[3].hash);
	ASSERT_EQ_INT(0xB2345678, lib_2[4].addr);
	ASSERT_EQ_INT(0xAB3C0E5E, lib_2[4].hash);

	ASSERT_EQ_INT(STATUS_DEF_OK, DEF_LIB_Sort_Check(&def));
	ASSERT_EQ_INT(0x12345679, lib_2[0].addr);
	ASSERT_EQ_INT(0xA93C0B38, lib_2[0].hash);
	ASSERT_EQ_INT(0x52345678, lib_2[1].addr);
	ASSERT_EQ_INT(0xAA3C0CCB, lib_2[1].hash);
	ASSERT_EQ_INT(0xB2345678, lib_2[2].addr);
	ASSERT_EQ_INT(0xAB3C0E5E, lib_2[2].hash);
	ASSERT_EQ_INT(0x32345678, lib_2[3].addr);
	ASSERT_EQ_INT(0xAE3C1317, lib_2[3].hash);
	ASSERT_EQ_INT(0xA2345678, lib_2[4].addr);
	ASSERT_EQ_INT(0xC891B1E1, lib_2[4].hash);

	DEF_LIB_SYM_T lib_name_collision[16] = { 0 };
	def.max = 16;
	def.cnt = 0;
	def.lib = lib_name_collision;
	Parse_Symbol(&lib_name_collision[0], "0x32345678 A Func_Name_1\n");
	Parse_Symbol(&lib_name_collision[1], "0x12345678 T Func_Name_2\n");
	Parse_Symbol(&lib_name_collision[2], "0x52345678 M Func_Name_A\n");
	Parse_Symbol(&lib_name_collision[3], "0xA2345678 C Const_Name_A\n");
	Parse_Symbol(&lib_name_collision[4], "0xB2345678 D Func_Name_9\n");
	Parse_Symbol(&lib_name_collision[5], "0xB2345678 D Func_Name_A\n");
	Parse_Symbol(&lib_name_collision[6], "0xB2345678 T Func_Name_6\n");
	def.cnt = 7;
	ASSERT_EQ_INT(STATUS_DEF_FAIL_LIB_COLLISION, DEF_LIB_Sort_Check(&def));

	DEF_LIB_SYM_T lib_hash_collision[8] = { 0 };
	def.max = 8;
	def.cnt = 0;
	def.lib = lib_hash_collision;
	Parse_Symbol(&lib_hash_collision[0], "0x32345678 A glbvs\n");
	Parse_Symbol(&lib_hash_collision[1], "0x12345678 T yacxa\n");
	Parse_Symbol(&lib_hash_collision[2], "0x52345678 M Func_Name_A\n");
	Parse_Symbol(&lib_hash_collision[3], "0xA2345678 C Const_Name_B\n");
	Parse_Symbol(&lib_hash_collision[4], "0xB2345678 D Func_Name_C\n");
	def.cnt = 5;
	ASSERT_EQ_INT(STATUS_DEF_FAIL_LIB_COLLISION, DEF_LIB_Sort_Check(&def));
}

EP3_INTERNAL void test_DEF_LIB_Get_Idx(void) {
	DEF_LIB_T def;
	DEF_LIB_SYM_T lib[8] = { 0 };
	def.max = 8;
	def.lib = lib;
	Parse_Symbol(&lib[0], "0x32345678 A Func_Name_1\n");
	Parse_Symbol(&lib[1], "0x12345678 T Func_Name_4\n");
	Parse_Symbol(&lib[2], "0x52345678 M Func_Name_5\n");
	Parse_Symbol(&lib[3], "0xA2345678 C Const_Name_4\n");
	Parse_Symbol(&lib[4], "0xB2345678 D Func_Name_6\n");
	def.cnt = 5;
	DEF_LIB_Sort_Check(&def);
	ASSERT_EQ_INT(0x12345679, lib[0].addr);
	ASSERT_EQ_INT(0xA93C0B38, lib[0].hash);
	ASSERT_EQ_INT(0x52345678, lib[1].addr);
	ASSERT_EQ_INT(0xAA3C0CCB, lib[1].hash);
	ASSERT_EQ_INT(0xB2345678, lib[2].addr);
	ASSERT_EQ_INT(0xAB3C0E5E, lib[2].hash);
	ASSERT_EQ_INT(0x32345678, lib[3].addr);
	ASSERT_EQ_INT(0xAE3C1317, lib[3].hash);
	ASSERT_EQ_INT(0xA2345678, lib[4].addr);
	ASSERT_EQ_INT(0xC891B1E1, lib[4].hash);

	ASSERT_EQ_INT(-1, DEF_LIB_Get_Idx(&def, 0x52345678));
	ASSERT_EQ_INT(-1, DEF_LIB_Get_Idx(&def, 0x00000001));
	ASSERT_EQ_INT(-1, DEF_LIB_Get_Idx(&def, 0x00000002));
	ASSERT_EQ_INT( 0, DEF_LIB_Get_Idx(&def, 0xA93C0B38));
	ASSERT_EQ_INT( 3, DEF_LIB_Get_Idx(&def, 0xAE3C1317));
	ASSERT_EQ_INT( 1, DEF_LIB_Get_Idx(&def, 0xAA3C0CCB));
	ASSERT_EQ_INT( 4, DEF_LIB_Get_Idx(&def, 0xC891B1E1));
	ASSERT_EQ_INT( 2, DEF_LIB_Get_Idx(&def, 0xAB3C0E5E));
	ASSERT_EQ_INT(-1, DEF_LIB_Get_Idx(&def, 0xC93C0B40));
}

EP3_INTERNAL void test_DEF_LIB_Get(void) {
	DEF_LIB_T def;
	DEF_LIB_SYM_T lib[8] = { 0 };
	def.max = 8;
	def.lib = lib;
	Parse_Symbol(&lib[0], "0x32345678 A Func_Name_1\n");
	Parse_Symbol(&lib[1], "0x12345678 T Func_Name_4\n");
	Parse_Symbol(&lib[2], "0x52345678 M Func_Name_5\n");
	Parse_Symbol(&lib[3], "0xA2345678 C Const_Name_4\n");
	Parse_Symbol(&lib[4], "0xB2345678 D Func_Name_6\n");
	def.cnt = 5;
	DEF_LIB_Sort_Check(&def);
	ASSERT_EQ_INT(0x12345679, lib[0].addr);
	ASSERT_EQ_INT(0xA93C0B38, lib[0].hash);
	ASSERT_EQ_INT(0x52345678, lib[1].addr);
	ASSERT_EQ_INT(0xAA3C0CCB, lib[1].hash);
	ASSERT_EQ_INT(0xB2345678, lib[2].addr);
	ASSERT_EQ_INT(0xAB3C0E5E, lib[2].hash);
	ASSERT_EQ_INT(0x32345678, lib[3].addr);
	ASSERT_EQ_INT(0xAE3C1317, lib[3].hash);
	ASSERT_EQ_INT(0xA2345678, lib[4].addr);
	ASSERT_EQ_INT(0xC891B1E1, lib[4].hash);

	BOOL found;
	ASSERT_EQ_INT(0x12345679, DEF_LIB_Get(&found, &def, 0xA93C0B38));
	ASSERT_TRUE(found);
	ASSERT_EQ_INT(0x32345678, DEF_LIB_Get(&found, &def, 0xAE3C1317));
	ASSERT_TRUE(found);
	ASSERT_EQ_INT(0x52345678, DEF_LIB_Get(&found, &def, 0xAA3C0CCB));
	ASSERT_TRUE(found);
	ASSERT_EQ_INT(0xA2345678, DEF_LIB_Get(&found, &def, 0xC891B1E1));
	ASSERT_TRUE(found);
	ASSERT_EQ_INT(0x00000000, DEF_LIB_Get(&found, &def, 0xC93C0B40));
	ASSERT_FALSE(found);
}

EP3_INTERNAL void test_DEF_LIB_Get_Value(void) {
	ASSERT_NOT_NULL(BSG_Base_Global_Host(FALSE));

	BOOL found;
	ASSERT_EQ_INT(0x0019BCFD, DEF_LIB_Get_Value(&found, FNV1A32("AFW_GetEvCode")));
	ASSERT_TRUE(found);

	ASSERT_NULL(BSG_Base_Global_Host(TRUE));
}

EP3_INTERNAL void test_DEF_LIB_Insert(void) {
	DEF_LIB_T def = { 0 };
	DEF_LIB_SYM_T lib[6] = { 0 };
	def.max = 6;
	def.lib = lib;
	Parse_Symbol(&lib[0], "0x32345678 A Func_Name_1\n");
	Parse_Symbol(&lib[1], "0x12345678 T Func_Name_4\n");
	Parse_Symbol(&lib[2], "0x52345678 M Func_Name_5\n");
	Parse_Symbol(&lib[3], "0xA2345678 C Const_Name_4\n");
	Parse_Symbol(&lib[4], "0xB2345678 D Func_Name_6\n");
	def.cnt = 5;
	DEF_LIB_Sort_Check(&def);
	ASSERT_EQ_INT(0x12345679, lib[0].addr);
	ASSERT_EQ_INT(0xA93C0B38, lib[0].hash);
	ASSERT_EQ_INT(0x52345678, lib[1].addr);
	ASSERT_EQ_INT(0xAA3C0CCB, lib[1].hash);
	ASSERT_EQ_INT(0xB2345678, lib[2].addr);
	ASSERT_EQ_INT(0xAB3C0E5E, lib[2].hash);
	ASSERT_EQ_INT(0x32345678, lib[3].addr);
	ASSERT_EQ_INT(0xAE3C1317, lib[3].hash);
	ASSERT_EQ_INT(0xA2345678, lib[4].addr);
	ASSERT_EQ_INT(0xC891B1E1, lib[4].hash);

	ASSERT_EQ_INT(STATUS_DEF_OK, DEF_LIB_Insert(&def, FNV1A32("New_Func_1"), 0xDEADBEEF));
	ASSERT_EQ_INT(6, def.cnt);
	ASSERT_EQ_INT(0x12345679, lib[0].addr);
	ASSERT_EQ_INT(0xA93C0B38, lib[0].hash);
	ASSERT_EQ_INT(0x52345678, lib[1].addr);
	ASSERT_EQ_INT(0xAA3C0CCB, lib[1].hash);
	ASSERT_EQ_INT(0xB2345678, lib[2].addr);
	ASSERT_EQ_INT(0xAB3C0E5E, lib[2].hash);
	ASSERT_EQ_INT(0x32345678, lib[3].addr);
	ASSERT_EQ_INT(0xAE3C1317, lib[3].hash);
	ASSERT_EQ_INT(0xDEADBEEF, lib[4].addr);
	ASSERT_EQ_INT(0xBE730FF8, lib[4].hash);
	ASSERT_EQ_INT(0xA2345678, lib[5].addr);
	ASSERT_EQ_INT(0xC891B1E1, lib[5].hash);

	ASSERT_EQ_INT(STATUS_DEF_OK, DEF_LIB_Insert(&def, FNV1A32("New_Func_1"), 0xDEADBEEF));
	ASSERT_EQ_INT(6, def.cnt);
	ASSERT_EQ_INT(0x12345679, lib[0].addr);
	ASSERT_EQ_INT(0xA93C0B38, lib[0].hash);
	ASSERT_EQ_INT(0x52345678, lib[1].addr);
	ASSERT_EQ_INT(0xAA3C0CCB, lib[1].hash);
	ASSERT_EQ_INT(0xB2345678, lib[2].addr);
	ASSERT_EQ_INT(0xAB3C0E5E, lib[2].hash);
	ASSERT_EQ_INT(0x32345678, lib[3].addr);
	ASSERT_EQ_INT(0xAE3C1317, lib[3].hash);
	ASSERT_EQ_INT(0xDEADBEEF, lib[4].addr);
	ASSERT_EQ_INT(0xBE730FF8, lib[4].hash);
	ASSERT_EQ_INT(0xA2345678, lib[5].addr);
	ASSERT_EQ_INT(0xC891B1E1, lib[5].hash);

	ASSERT_EQ_INT(STATUS_DEF_OK, DEF_LIB_Insert(&def, FNV1A32("New_Func_1"), 0x1EE11001));
	ASSERT_EQ_INT(6, def.cnt);
	ASSERT_EQ_INT(0x12345679, lib[0].addr);
	ASSERT_EQ_INT(0xA93C0B38, lib[0].hash);
	ASSERT_EQ_INT(0x52345678, lib[1].addr);
	ASSERT_EQ_INT(0xAA3C0CCB, lib[1].hash);
	ASSERT_EQ_INT(0xB2345678, lib[2].addr);
	ASSERT_EQ_INT(0xAB3C0E5E, lib[2].hash);
	ASSERT_EQ_INT(0x32345678, lib[3].addr);
	ASSERT_EQ_INT(0xAE3C1317, lib[3].hash);
	ASSERT_EQ_INT(0x1EE11001, lib[4].addr);
	ASSERT_EQ_INT(0xBE730FF8, lib[4].hash);
	ASSERT_EQ_INT(0xA2345678, lib[5].addr);
	ASSERT_EQ_INT(0xC891B1E1, lib[5].hash);

	ASSERT_EQ_INT(STATUS_DEF_FAIL_LIB_FULL, DEF_LIB_Insert(&def, FNV1A32("New_Func_2"), 0xDEADBEEF));
	ASSERT_EQ_INT(6, def.cnt);
	ASSERT_EQ_INT(0x12345679, lib[0].addr);
	ASSERT_EQ_INT(0xA93C0B38, lib[0].hash);
	ASSERT_EQ_INT(0x52345678, lib[1].addr);
	ASSERT_EQ_INT(0xAA3C0CCB, lib[1].hash);
	ASSERT_EQ_INT(0xB2345678, lib[2].addr);
	ASSERT_EQ_INT(0xAB3C0E5E, lib[2].hash);
	ASSERT_EQ_INT(0x32345678, lib[3].addr);
	ASSERT_EQ_INT(0xAE3C1317, lib[3].hash);
	ASSERT_EQ_INT(0x1EE11001, lib[4].addr);
	ASSERT_EQ_INT(0xBE730FF8, lib[4].hash);
	ASSERT_EQ_INT(0xA2345678, lib[5].addr);
	ASSERT_EQ_INT(0xC891B1E1, lib[5].hash);

	ASSERT_EQ_INT(STATUS_DEF_OK, DEF_LIB_Insert(&def, FNV1A32("New_Func_1"), 0xBEEFDEAD));
	ASSERT_EQ_INT(6, def.cnt);
	ASSERT_EQ_INT(0x12345679, lib[0].addr);
	ASSERT_EQ_INT(0xA93C0B38, lib[0].hash);
	ASSERT_EQ_INT(0x52345678, lib[1].addr);
	ASSERT_EQ_INT(0xAA3C0CCB, lib[1].hash);
	ASSERT_EQ_INT(0xB2345678, lib[2].addr);
	ASSERT_EQ_INT(0xAB3C0E5E, lib[2].hash);
	ASSERT_EQ_INT(0x32345678, lib[3].addr);
	ASSERT_EQ_INT(0xAE3C1317, lib[3].hash);
	ASSERT_EQ_INT(0xBEEFDEAD, lib[4].addr);
	ASSERT_EQ_INT(0xBE730FF8, lib[4].hash);
	ASSERT_EQ_INT(0xA2345678, lib[5].addr);
	ASSERT_EQ_INT(0xC891B1E1, lib[5].hash);
}

EP3_INTERNAL void test_DEF_LIB_Delete(void) {
	DEF_LIB_T def = { 0 };
	DEF_LIB_SYM_T lib[6] = { 0 };
	def.max = 6;
	def.lib = lib;
	Parse_Symbol(&lib[0], "0x32345678 A Func_Name_1\n");
	Parse_Symbol(&lib[1], "0x12345678 T Func_Name_4\n");
	Parse_Symbol(&lib[2], "0x52345678 M Func_Name_5\n");
	Parse_Symbol(&lib[3], "0xA2345678 C Const_Name_4\n");
	Parse_Symbol(&lib[4], "0xB2345678 D Func_Name_6\n");
	def.cnt = 5;
	DEF_LIB_Sort_Check(&def);
	ASSERT_EQ_INT(0x12345679, lib[0].addr);
	ASSERT_EQ_INT(0xA93C0B38, lib[0].hash);
	ASSERT_EQ_INT(0x52345678, lib[1].addr);
	ASSERT_EQ_INT(0xAA3C0CCB, lib[1].hash);
	ASSERT_EQ_INT(0xB2345678, lib[2].addr);
	ASSERT_EQ_INT(0xAB3C0E5E, lib[2].hash);
	ASSERT_EQ_INT(0x32345678, lib[3].addr);
	ASSERT_EQ_INT(0xAE3C1317, lib[3].hash);
	ASSERT_EQ_INT(0xA2345678, lib[4].addr);
	ASSERT_EQ_INT(0xC891B1E1, lib[4].hash);

	ASSERT_EQ_INT(STATUS_DEF_FAIL_LIB_SYM_NOT_FOUND, DEF_LIB_Delete(&def, FNV1A32("Func_Name_41")));
	ASSERT_EQ_INT(5, def.cnt);
	ASSERT_EQ_INT(0x12345679, lib[0].addr);
	ASSERT_EQ_INT(0xA93C0B38, lib[0].hash);
	ASSERT_EQ_INT(0x52345678, lib[1].addr);
	ASSERT_EQ_INT(0xAA3C0CCB, lib[1].hash);
	ASSERT_EQ_INT(0xB2345678, lib[2].addr);
	ASSERT_EQ_INT(0xAB3C0E5E, lib[2].hash);
	ASSERT_EQ_INT(0x32345678, lib[3].addr);
	ASSERT_EQ_INT(0xAE3C1317, lib[3].hash);
	ASSERT_EQ_INT(0xA2345678, lib[4].addr);
	ASSERT_EQ_INT(0xC891B1E1, lib[4].hash);

	ASSERT_EQ_INT(STATUS_DEF_OK, DEF_LIB_Delete(&def, FNV1A32("Func_Name_5")));
	ASSERT_EQ_INT(4, def.cnt);
	ASSERT_EQ_INT(0x12345679, lib[0].addr);
	ASSERT_EQ_INT(0xA93C0B38, lib[0].hash);
	ASSERT_EQ_INT(0xB2345678, lib[1].addr);
	ASSERT_EQ_INT(0xAB3C0E5E, lib[1].hash);
	ASSERT_EQ_INT(0x32345678, lib[2].addr);
	ASSERT_EQ_INT(0xAE3C1317, lib[2].hash);
	ASSERT_EQ_INT(0xA2345678, lib[3].addr);
	ASSERT_EQ_INT(0xC891B1E1, lib[3].hash);
	ASSERT_EQ_INT(0x00000000, lib[4].addr);
	ASSERT_EQ_INT(0x00000000, lib[4].hash);

	ASSERT_EQ_INT(STATUS_DEF_OK, DEF_LIB_Delete(&def, FNV1A32("Func_Name_6")));
	ASSERT_EQ_INT(3, def.cnt);
	ASSERT_EQ_INT(0x12345679, lib[0].addr);
	ASSERT_EQ_INT(0xA93C0B38, lib[0].hash);
	ASSERT_EQ_INT(0x32345678, lib[1].addr);
	ASSERT_EQ_INT(0xAE3C1317, lib[1].hash);
	ASSERT_EQ_INT(0xA2345678, lib[2].addr);
	ASSERT_EQ_INT(0xC891B1E1, lib[2].hash);
	ASSERT_EQ_INT(0x00000000, lib[3].addr);
	ASSERT_EQ_INT(0x00000000, lib[3].hash);
	ASSERT_EQ_INT(0x00000000, lib[4].addr);
	ASSERT_EQ_INT(0x00000000, lib[4].hash);
}

EP3_INTERNAL void test_DEF_LIB_Parse(void) {
	DEF_LIB_T def = { 0 };
	DEF_LIB_SYM_T lib[8] = { 0 };

	def.max = 8;
	def.lib = lib;
	ASSERT_EQ_INT(STATUS_DEF_FAIL_ARGS_NULL, DEF_LIB_Parse(NULL, NULL));
	ASSERT_EQ_INT(STATUS_DEF_FAIL_ARGS_EMPTY, DEF_LIB_Parse(&def, NULL));
	ASSERT_EQ_INT(STATUS_DEF_FAIL_ARGS_EMPTY, DEF_LIB_Parse(&def, ""));
	ASSERT_EQ_INT(STATUS_DEF_FAIL_PARSE_HEADER, DEF_LIB_Parse(&def, "NULL"));

	const char *def_pfw = \
		"# Aleph-generated definitions\n" \
		"# https://github.com/MotoFanRu/P2K-ELF-SDK\n" \
		"#\n" \
		"# PFW AAC330_TA02_G_06.03.25R\n" \
		"# VER EP3_30-Mar-2026\n" \
		"# CPU ARM7\n" \
	;
	ASSERT_EQ_INT(STATUS_DEF_FAIL_PARSE_HEADER_PFW, DEF_LIB_Parse(&def, def_pfw));

	const char *def_ver = \
		"# Aleph-generated definitions\n" \
		"# https://github.com/MotoFanRu/P2K-ELF-SDK\n" \
		"#\n" \
		"# PFW C330_TA02_G_06.03.25R\n" \
		"# VER AAEP3_30-Mar-2026\n" \
		"# CPU ARM7\n" \
	;
	ASSERT_EQ_INT(STATUS_DEF_FAIL_PARSE_HEADER_VER, DEF_LIB_Parse(&def, def_ver));

	const char *def_cpu = \
		"# Aleph-generated definitions\n" \
		"# https://github.com/MotoFanRu/P2K-ELF-SDK\n" \
		"#\n" \
		"# PFW C330_TA02_G_06.03.25R\n" \
		"# VER EP3_30-Mar-2026\n" \
		"# CPU NONE\n" \
	;
	ASSERT_EQ_INT(STATUS_DEF_FAIL_PARSE_HEADER_CPU, DEF_LIB_Parse(&def, def_cpu));

	const char *def_1 = \
		"# Aleph-generated definitions\n" \
		"# https://github.com/MotoFanRu/P2K-ELF-SDK\n" \
		"#\n" \
		"# PFW C330_TA02_G_06.03.25R\n" \
		"# VER EP3_30-Mar-2026\n" \
		"# CPU ARM7\n" \
	;
	ASSERT_EQ_INT(STATUS_DEF_FAIL_LIB_EMPTY, DEF_LIB_Parse(&def, def_1));

	const char *def_2 = \
		"# Aleph-generated definitions\n" \
		"# https://github.com/MotoFanRu/P2K-ELF-SDK\n" \
		"#\n" \
		"# PFW C330_TA02_G_06.03.25R\n" \
		"# VER EP3_30-Mar-2026\n" \
		"# CPU ARM7\n" \
		"\n" \
	;
	ASSERT_EQ_INT(STATUS_DEF_FAIL_LIB_EMPTY, DEF_LIB_Parse(&def, def_2));

	const char *def_3 = \
		"# Aleph-generated definitions\n" \
		"# https://github.com/MotoFanRu/P2K-ELF-SDK\n" \
		"#\n" \
		"# PFW C330_TA02_G_06.03.25R\n" \
		"# VER EP3_30-Mar-2026\n" \
		"# CPU ARM7\n" \
		"\n" \
		"0x0019BCFC T AFW_GetEvCode\n" \
	;
	ASSERT_EQ_INT(STATUS_DEF_OK_PARSE, DEF_LIB_Parse(&def, def_3));
	ASSERT_EQ_INT(1, def.cnt);
	ASSERT_EQ_INT(FNV1A32("AFW_GetEvCode"), lib[0].hash);
	ASSERT_EQ_INT(0x0019BCFD, lib[0].addr);
	memset(lib, 0, sizeof(DEF_LIB_SYM_T) * 8);
	def.cnt = 0;

	const char *def_4 = \
		"# Aleph-generated definitions\n" \
		"# https://github.com/MotoFanRu/P2K-ELF-SDK\n" \
		"#\n" \
		"# PFW C330_TA02_G_06.03.25R\n" \
		"# VER EP3_30-Mar-2026\n" \
		"# CPU ARM7\n" \
		"\n" \
		"0x0019BCFC T AFW_GetEvCode\n" \
		"0x0019BF94 A AFW_InquireRoutingStackByRegId\n" \
	;
	ASSERT_EQ_INT(STATUS_DEF_OK_PARSE, DEF_LIB_Parse(&def, def_4));
	ASSERT_EQ_INT(2, def.cnt);
	ASSERT_EQ_INT(FNV1A32("AFW_InquireRoutingStackByRegId"), lib[0].hash);
	ASSERT_EQ_INT(0x0019BF94, lib[0].addr);
	ASSERT_EQ_INT(FNV1A32("AFW_GetEvCode"), lib[1].hash);
	ASSERT_EQ_INT(0x0019BCFD, lib[1].addr);
	memset(lib, 0, sizeof(DEF_LIB_SYM_T) * 8);
	def.cnt = 0;

	const char *def_5 = \
		"# PFW C330_TA02_G_06.03.25R\n" \
		"# VER EP3_30-Mar-2026\n" \
		"# CPU ARM7\n" \
		"\n" \
		"0x0019BCFC T AFW_GetEvCode\n" \
		"0x0019BF94 A AFW_InquireRoutingStackByRegId\n" \
		"0x00156BA6 T APP_CALC_MainRegister\n" \
		"0x00151B56 T APP_ConsumeEv\n" \
		"0x00151C86 T APP_Exit\n" \
		"0xA2345678 C Const_Name_4\n" \
		;
	ASSERT_EQ_INT(STATUS_DEF_OK_PARSE, DEF_LIB_Parse(&def, def_5));
	ASSERT_EQ_INT(6, def.cnt);
	ASSERT_EQ_INT(FNV1A32("APP_CALC_MainRegister"), lib[0].hash);
	ASSERT_EQ_INT(0x00156BA7, lib[0].addr);
	ASSERT_EQ_INT(FNV1A32("APP_ConsumeEv"), lib[1].hash);
	ASSERT_EQ_INT(0x00151B57, lib[1].addr);
	ASSERT_EQ_INT(FNV1A32("APP_Exit"), lib[2].hash);
	ASSERT_EQ_INT(0x00151C87, lib[2].addr);
	ASSERT_EQ_INT(FNV1A32("AFW_InquireRoutingStackByRegId"), lib[3].hash);
	ASSERT_EQ_INT(0x0019BF94, lib[3].addr);
	ASSERT_EQ_INT(FNV1A32("AFW_GetEvCode"), lib[4].hash);
	ASSERT_EQ_INT(0x0019BCFD, lib[4].addr);
	ASSERT_EQ_INT(0xC891B1E1, lib[5].hash);
	ASSERT_EQ_INT(0xA2345678, lib[5].addr);
	memset(lib, 0, sizeof(DEF_LIB_SYM_T) * 8);
	def.cnt = 0;

	const char *def_5_win = \
		"# PFW C330_TA02_G_06.03.25R\r\n" \
		"# VER EP3_30-Mar-2026\r\n" \
		"# CPU ARM7\r\n" \
		"\r\n" \
		"0x0019BCFC T AFW_GetEvCode\r\n" \
		"0x0019BF94 A AFW_InquireRoutingStackByRegId\r\n" \
		"0x00156BA6 T APP_CALC_MainRegister\r\n" \
		"0x00151B56 T APP_ConsumeEv\r\n" \
		"0x00151C86 T APP_Exit\r\n" \
		"0xA2345678 C Const_Name_4\r\n" \
		;
	ASSERT_EQ_INT(STATUS_DEF_OK_PARSE, DEF_LIB_Parse(&def, def_5_win));
	ASSERT_EQ_INT(6, def.cnt);
	ASSERT_EQ_INT(FNV1A32("APP_CALC_MainRegister"), lib[0].hash);
	ASSERT_EQ_INT(0x00156BA7, lib[0].addr);
	ASSERT_EQ_INT(FNV1A32("APP_ConsumeEv"), lib[1].hash);
	ASSERT_EQ_INT(0x00151B57, lib[1].addr);
	ASSERT_EQ_INT(FNV1A32("APP_Exit"), lib[2].hash);
	ASSERT_EQ_INT(0x00151C87, lib[2].addr);
	ASSERT_EQ_INT(FNV1A32("AFW_InquireRoutingStackByRegId"), lib[3].hash);
	ASSERT_EQ_INT(0x0019BF94, lib[3].addr);
	ASSERT_EQ_INT(FNV1A32("AFW_GetEvCode"), lib[4].hash);
	ASSERT_EQ_INT(0x0019BCFD, lib[4].addr);
	ASSERT_EQ_INT(0xC891B1E1, lib[5].hash);
	ASSERT_EQ_INT(0xA2345678, lib[5].addr);
	memset(lib, 0, sizeof(DEF_LIB_SYM_T) * 8);
	def.cnt = 0;

	const char *def_6_1 = \
		"# PFW C330_TA02_G_06.03.25R\n" \
		"# VER EP3_30-Mar-2026\n" \
		"# CPU ARM7\n" \
		"\n" \
		"0x0019BCFC T AFW_GetEvCode\n" \
		"0x0019BF94 A AFW_InquireRoutingStackByRegId\n" \
		"0x00156BA6 T APP_CALC_MainRegister\n" \
		"0x00151B56 T APP_ConsumeEv\n" \
		"0x00151C86 T APP_Exit\n" \
		"0xA2345678 CZConst_Name_4\n" \
	;
	ASSERT_EQ_INT(STATUS_DEF_FAIL_PARSE_SYM_FORMAT, DEF_LIB_Parse(&def, def_6_1));
	ASSERT_EQ_INT(5, def.cnt);
	ASSERT_EQ_INT(FNV1A32("APP_CALC_MainRegister"), lib[0].hash);
	ASSERT_EQ_INT(0x00156BA7, lib[0].addr);
	ASSERT_EQ_INT(FNV1A32("APP_ConsumeEv"), lib[1].hash);
	ASSERT_EQ_INT(0x00151B57, lib[1].addr);
	ASSERT_EQ_INT(FNV1A32("APP_Exit"), lib[2].hash);
	ASSERT_EQ_INT(0x00151C87, lib[2].addr);
	ASSERT_EQ_INT(FNV1A32("AFW_InquireRoutingStackByRegId"), lib[3].hash);
	ASSERT_EQ_INT(0x0019BF94, lib[3].addr);
	ASSERT_EQ_INT(FNV1A32("AFW_GetEvCode"), lib[4].hash);
	ASSERT_EQ_INT(0x0019BCFD, lib[4].addr);
	memset(lib, 0, sizeof(DEF_LIB_SYM_T) * 8);
	def.cnt = 0;

	const char *def_6_2 = \
		"# PFW C330_TA02_G_06.03.25R\n" \
		"# VER EP3_30-Mar-2026\n" \
		"# CPU ARM7\n" \
		"\n" \
		"0x0019BCFC T AFW_GetEvCode\n" \
		"0x0019BF94 A AFW_InquireRoutingStackByRegId\n" \
		"0x00156BA6 T APP_CALC_MainRegister\n" \
		"0x00151B56 T APP_ConsumeEv\n" \
		"0x00151C86 T APP_Exit\n" \
		"0x00151C8A T Func_Long_Name_Long_Name_Long_Name_Long_Name_Long_Name_Long_Name_Long_Name_Long_\n" \
	;
	ASSERT_EQ_INT(STATUS_DEF_FAIL_ARGS_WRONG, DEF_LIB_Parse(&def, def_6_2));
	ASSERT_EQ_INT(5, def.cnt);
	ASSERT_EQ_INT(FNV1A32("APP_CALC_MainRegister"), lib[0].hash);
	ASSERT_EQ_INT(0x00156BA7, lib[0].addr);
	ASSERT_EQ_INT(FNV1A32("APP_ConsumeEv"), lib[1].hash);
	ASSERT_EQ_INT(0x00151B57, lib[1].addr);
	ASSERT_EQ_INT(FNV1A32("APP_Exit"), lib[2].hash);
	ASSERT_EQ_INT(0x00151C87, lib[2].addr);
	ASSERT_EQ_INT(FNV1A32("AFW_InquireRoutingStackByRegId"), lib[3].hash);
	ASSERT_EQ_INT(0x0019BF94, lib[3].addr);
	ASSERT_EQ_INT(FNV1A32("AFW_GetEvCode"), lib[4].hash);
	ASSERT_EQ_INT(0x0019BCFD, lib[4].addr);
	memset(lib, 0, sizeof(DEF_LIB_SYM_T) * 8);
	def.cnt = 0;

	const char *def_6_3 = \
		"# PFW C330_TA02_G_06.03.25R\n" \
		"# VER EP3_30-Mar-2026\n" \
		"# CPU ARM7\n" \
		"\n" \
		"0x0019BCFC T AFW_GetEvCode\n" \
		"0x0019BF94 A AFW_InquireRoutingStackByRegId\n" \
		"0x00156BA6 T APP_CALC_MainRegister\n" \
		"0x00151B56 T APP_ConsumeEv\n" \
		"0x00151C86 T APP_Exit\n" \
		"0xA2345678 C Const_Name_4\n" \
		"0x00151C8A T Function_1\n" \
		"0x00151C8C T Function_2\n" \
		"0x00151C8E T Function_3\n" \
	;
	ASSERT_EQ_INT(STATUS_DEF_FAIL_LIB_FULL, DEF_LIB_Parse(&def, def_6_3));
	ASSERT_EQ_INT(8, def.cnt);
	ASSERT_EQ_INT(FNV1A32("APP_CALC_MainRegister"), lib[0].hash);
	ASSERT_EQ_INT(0x00156BA7, lib[0].addr);
	ASSERT_EQ_INT(FNV1A32("APP_ConsumeEv"), lib[1].hash);
	ASSERT_EQ_INT(0x00151B57, lib[1].addr);
	ASSERT_EQ_INT(FNV1A32("APP_Exit"), lib[2].hash);
	ASSERT_EQ_INT(0x00151C87, lib[2].addr);
	ASSERT_EQ_INT(FNV1A32("AFW_InquireRoutingStackByRegId"), lib[3].hash);
	ASSERT_EQ_INT(0x0019BF94, lib[3].addr);
	ASSERT_EQ_INT(FNV1A32("AFW_GetEvCode"), lib[4].hash);
	ASSERT_EQ_INT(0x0019BCFD, lib[4].addr);
	ASSERT_EQ_INT(0xC891B1E1, lib[5].hash);
	ASSERT_EQ_INT(0xA2345678, lib[5].addr);
	memset(lib, 0, sizeof(DEF_LIB_SYM_T) * 8);
	def.cnt = 0;

	const char *def_5_1 = \
		"# PFW C330_TA02_G_06.03.25R\n" \
		"# VER EP3_30-Mar-2026\n" \
		"# CPU ARM7\n" \
		"\n" \
		"0x0019BCFC T AFW_GetEvCode\n" \
		"0x0019BF94 A AFW_InquireRoutingStackByRegId\n" \
		"0x00156BA6 T APP_CALC_MainRegister\n" \
		"0x00151B56 T APP_ConsumeEv\n" \
		"0x00151C86 T APP_Exit\n" \
		;
	ASSERT_EQ_INT(STATUS_DEF_OK_PARSE, DEF_LIB_Parse(&def, def_5_1));
	ASSERT_EQ_INT(5, def.cnt);
	ASSERT_EQ_INT(FNV1A32("APP_CALC_MainRegister"), lib[0].hash);
	ASSERT_EQ_INT(0x00156BA7, lib[0].addr);
	ASSERT_EQ_INT(FNV1A32("APP_ConsumeEv"), lib[1].hash);
	ASSERT_EQ_INT(0x00151B57, lib[1].addr);
	ASSERT_EQ_INT(FNV1A32("APP_Exit"), lib[2].hash);
	ASSERT_EQ_INT(0x00151C87, lib[2].addr);
	ASSERT_EQ_INT(FNV1A32("AFW_InquireRoutingStackByRegId"), lib[3].hash);
	ASSERT_EQ_INT(0x0019BF94, lib[3].addr);
	ASSERT_EQ_INT(FNV1A32("AFW_GetEvCode"), lib[4].hash);
	ASSERT_EQ_INT(0x0019BCFD, lib[4].addr);

	const char *def_5_2 = \
		"# PFW C330_TA02_G_06.03.25R\n" \
		"# VER EP3_30-Mar-2026\n" \
		"# CPU ARM7\n" \
		"\n" \
		"0x0019BCFC T AFW_GetEvCode\n" \
		"0x0019BF94 A AFW_InquireRoutingStackByRegId\n" \
		"0x00156BA6 T APP_CALC_MainRegister\n" \
		"0x00151B56 T APP_ConsumeEv\n" \
		"0x00151C8A T APP_Exit\n" \
		;
	ASSERT_EQ_INT(STATUS_DEF_OK_PARSE, DEF_LIB_Parse(&def, def_5_2));
	ASSERT_EQ_INT(5, def.cnt);
	ASSERT_EQ_INT(FNV1A32("APP_CALC_MainRegister"), lib[0].hash);
	ASSERT_EQ_INT(0x00156BA7, lib[0].addr);
	ASSERT_EQ_INT(FNV1A32("APP_ConsumeEv"), lib[1].hash);
	ASSERT_EQ_INT(0x00151B57, lib[1].addr);
	ASSERT_EQ_INT(FNV1A32("APP_Exit"), lib[2].hash);
	ASSERT_EQ_INT(0x00151C8B, lib[2].addr);
	ASSERT_EQ_INT(FNV1A32("AFW_InquireRoutingStackByRegId"), lib[3].hash);
	ASSERT_EQ_INT(0x0019BF94, lib[3].addr);
	ASSERT_EQ_INT(FNV1A32("AFW_GetEvCode"), lib[4].hash);
	ASSERT_EQ_INT(0x0019BCFD, lib[4].addr);

	const char *def_5_3 = \
		"# PFW C330_TA02_G_06.03.25R\n" \
		"# VER EP3_30-Mar-2026\n" \
		"# CPU ARM7\n" \
		"\n" \
		"0x0019BCFC T AFW_GetEvCode\n" \
		"0x0019BF94 A AFW_InquireRoutingStackByRegId\n" \
		"0x00156BA6 T APP_CALC_MainRegister\n" \
		"0x00151B56 T APP_ConsumeEv\n" \
		"0x00151B5A T AFW_ConsumeEvPrivate\n" \
		"0x00151C8A T APP_Exit\n" \
		;
	ASSERT_EQ_INT(STATUS_DEF_OK_PARSE, DEF_LIB_Parse(&def, def_5_3));
	ASSERT_EQ_INT(6, def.cnt);
	ASSERT_EQ_INT(FNV1A32("APP_CALC_MainRegister"), lib[0].hash);
	ASSERT_EQ_INT(0x00156BA7, lib[0].addr);
	ASSERT_EQ_INT(FNV1A32("APP_ConsumeEv"), lib[1].hash);
	ASSERT_EQ_INT(0x00151B57, lib[1].addr);
	ASSERT_EQ_INT(FNV1A32("APP_Exit"), lib[2].hash);
	ASSERT_EQ_INT(0x00151C8B, lib[2].addr);
	ASSERT_EQ_INT(FNV1A32("AFW_ConsumeEvPrivate"), lib[3].hash);
	ASSERT_EQ_INT(0x00151B5B, lib[3].addr);
	ASSERT_EQ_INT(FNV1A32("AFW_InquireRoutingStackByRegId"), lib[4].hash);
	ASSERT_EQ_INT(0x0019BF94, lib[4].addr);
	ASSERT_EQ_INT(FNV1A32("AFW_GetEvCode"), lib[5].hash);
	ASSERT_EQ_INT(0x0019BCFD, lib[5].addr);
}

EP3_INTERNAL void test_DEF_LIB_Load(void) {
	DEF_LIB_T def = { 0 };

	const UINT16 def_max = 1024;
	DEF_LIB_SYM_T *lib = (DEF_LIB_SYM_T *) malloc(sizeof(DEF_LIB_SYM_T) * def_max);
	memset((void *) lib, 0, sizeof(DEF_LIB_SYM_T) * def_max);
	def.max = def_max;
	def.lib = lib;

	ASSERT_EQ_INT(STATUS_DEF_FAIL_ARGS_NULL, DEF_LIB_Load(NULL, NULL));
	ASSERT_EQ_INT(STATUS_DEF_FAIL_ARGS_EMPTY, DEF_LIB_Load(&def, NULL));
	ASSERT_EQ_INT(STATUS_DEF_FAIL_ARGS_EMPTY, DEF_LIB_Load(&def, ""));

	ASSERT_EQ_INT(STATUS_FST_FAIL_FILE_TOO_SMALL_OR_NOT_EXIST, DEF_LIB_Load(&def, " "));
	ASSERT_EQ_INT(STATUS_FST_FAIL_FILE_TOO_SMALL_OR_NOT_EXIST, DEF_LIB_Load(&def, "not_found.def"));
	ASSERT_EQ_INT(STATUS_FST_FAIL_FILE_TOO_SMALL_OR_NOT_EXIST, DEF_LIB_Load(&def, "ep3_small.def"));

	ASSERT_EQ_INT(STATUS_DEF_OK, DEF_LIB_Load(&def, EP3_ELF_DEF_NAME));
	ASSERT_EQ_INT(STATUS_DEF_OK, DEF_LIB_Load(&def, "ep3_crlf.def"));
	ASSERT_EQ_INT(52, def.cnt);
	ASSERT_EQ_INT(STATUS_DEF_OK, DEF_LIB_Load(&def, "ep3_no_lf.def"));
	ASSERT_EQ_INT(52, def.cnt);
	ASSERT_EQ_INT(STATUS_DEF_OK, DEF_LIB_Load(&def, "ep3_no_crlf.def"));
	ASSERT_EQ_INT(52, def.cnt);

	free((void *) lib);
}

EP3_INTERNAL void test_DEF_LIB_Init(void) {
	DEF_LIB_T *def = NULL;
	ASSERT_NULL(def);

	ASSERT_EQ_INT(STATUS_DEF_FAIL_ARGS_NULL, DEF_LIB_Init(NULL, 0, NULL));
	ASSERT_NULL(def);

	ASSERT_EQ_INT(STATUS_DEF_FAIL_ARGS_WRONG, DEF_LIB_Init(&def, 0, NULL));
	ASSERT_NULL(def);

	ASSERT_EQ_INT(STATUS_DEF_FAIL_ARGS_EMPTY, DEF_LIB_Init(&def, 256, NULL));
	ASSERT_NULL(def);

	ASSERT_EQ_INT(STATUS_DEF_FAIL_ARGS_EMPTY, DEF_LIB_Init(&def, 256, ""));
	ASSERT_NULL(def);

	ASSERT_EQ_INT(STATUS_DEF_OK, DEF_LIB_Init(&def, 256, EP3_ELF_DEF_NAME));
	ASSERT_NOT_NULL(def);
	free((void *) def->lib);
	free((void *) def);
}

EP3_INTERNAL void test_EP3_DEF_LIB_Reload(void) {
	ASSERT_NOT_NULL(BSG_Base_Global_Host(FALSE));

	ASSERT_EQ_INT(STATUS_DEF_OK, EP3_DEF_LIB_Reload());

	ASSERT_NULL(BSG_Base_Global_Host(TRUE));
}

EP3_INTERNAL void test_P2K_EP3_DEF_Library(void) {
	RUN_TEST(test_Check_PFW);
	RUN_TEST(test_Check_VER);
	RUN_TEST(test_Check_CPU);
	RUN_TEST(test_Parse_Symbol);

	RUN_TEST(test_DEF_LIB_Sort_Check);
	RUN_TEST(test_DEF_LIB_Get_Idx);
	RUN_TEST(test_DEF_LIB_Get);
	RUN_TEST(test_DEF_LIB_Get_Value);
	RUN_TEST(test_DEF_LIB_Insert);
	RUN_TEST(test_DEF_LIB_Delete);
	RUN_TEST(test_DEF_LIB_Parse);
	RUN_TEST(test_DEF_LIB_Load);

	RUN_TEST(test_DEF_LIB_Init);

	RUN_TEST(test_EP3_DEF_LIB_Reload);
}

int main(void) {
	test_P2K_EP3_DEF_Library();
	return RESULT_OK;
}
