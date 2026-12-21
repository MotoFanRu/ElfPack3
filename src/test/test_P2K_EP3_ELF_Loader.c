#include <P2K_SDK_Base.h>
#include <P2K_DL_File_System.h>
#include <P2K_UIS_Ustring_Portable.h>

#include <P2K_EP3_Test.h>

#include <P2K_EP3_Base.h>
#include <P2K_EP3_Args.h>
#include <P2K_EP3_File_System.h>
#include <P2K_EP3_ELF.h>
#include <P2K_EP3_ELF_Loader.h>

EP3_INTERNAL void test_ELF_LDR_Check_Header(void) {
	Elf32_Ehdr ehdr;

	DL_FS_HANDLE_T file_handle;
	DL_FS_SIZE_T file_size;
	ASSERT_EQ_INT(STATUS_FST_OK, FS_Check_Open_File(
		&file_handle, &file_size,
		FS_FILE_SIZE_TOO_SMALL, FS_FILE_SIZE_TOO_LARGE,
		DL_FS_READ_MODE, L"elf_ale/hello.elf"
	));
	ASSERT_TRUE(file_handle != DL_FS_HANDLE_INVALID);
	DL_FS_COUNT_T read_elements_count;
	ASSERT_EQ_INT(DL_FS_RESULT_SUCCESS, DL_FsReadFile(
		&ehdr, sizeof(Elf32_Ehdr), 1, file_handle, &read_elements_count
	));
	ASSERT_EQ_INT(1, read_elements_count);

	ASSERT_EQ_INT(STATUS_ELF_FAIL_ARGS_NULL, ELF_LDR_Check_Header(NULL));

	ASSERT_EQ_INT(STATUS_ELF_OK, ELF_LDR_Check_Header(&ehdr));

	ASSERT_EQ_INT(STATUS_ELF_OK, ELF_LDR_Check_Header(&ehdr));

	ehdr.e_ident[EI_MAG0] = 0x2F;
	ASSERT_EQ_INT(STATUS_ELF_FAIL_EHDR_MAGIC, ELF_LDR_Check_Header(&ehdr));

	ehdr.e_ident[EI_MAG0] = 0x7F;
	ehdr.e_ident[EI_MAG1] = 'L';
	ehdr.e_ident[EI_MAG2] = 'I';
	ehdr.e_ident[EI_MAG3] = 'B';
	ASSERT_EQ_INT(STATUS_ELF_FAIL_EHDR_MAGIC, ELF_LDR_Check_Header(&ehdr));

	ehdr.e_ident[EI_MAG1] = 'E';
	ehdr.e_ident[EI_MAG2] = 'L';
	ehdr.e_ident[EI_MAG3] = 'F';
	ASSERT_EQ_INT(STATUS_ELF_OK, ELF_LDR_Check_Header(&ehdr));

	ehdr.e_ident[EI_CLASS] = 2;
	ASSERT_EQ_INT(STATUS_ELF_FAIL_EHDR_BITNESS, ELF_LDR_Check_Header(&ehdr));
	ehdr.e_ident[EI_CLASS] = 1;

	ehdr.e_ident[EI_DATA] = 2;
	ASSERT_EQ_INT(STATUS_ELF_FAIL_EHDR_ENDIANNESS, ELF_LDR_Check_Header(&ehdr));
	ehdr.e_ident[EI_DATA] = 1;

	ehdr.e_ident[EI_VERSION] = 2;
	ASSERT_EQ_INT(STATUS_ELF_FAIL_EHDR_VERSION, ELF_LDR_Check_Header(&ehdr));
	ehdr.e_ident[EI_VERSION] = 1;

	ehdr.e_ident[EI_OSABI] = 1;
	ASSERT_EQ_INT(STATUS_ELF_FAIL_EHDR_ABI, ELF_LDR_Check_Header(&ehdr));
	ehdr.e_ident[EI_OSABI] = 0;

	ehdr.e_ident[EI_ABIVERSION] = 1;
	ASSERT_EQ_INT(STATUS_ELF_FAIL_EHDR_ABI_VERSION, ELF_LDR_Check_Header(&ehdr));
	ehdr.e_ident[EI_ABIVERSION] = 0;

	const Elf32_Half prev = ehdr.e_type;
	ehdr.e_type = 0;
	ASSERT_EQ_INT(STATUS_ELF_FAIL_EHDR_TYPE, ELF_LDR_Check_Header(&ehdr));
	ehdr.e_type = 4;
	ASSERT_EQ_INT(STATUS_ELF_FAIL_EHDR_TYPE, ELF_LDR_Check_Header(&ehdr));
	ehdr.e_type = 1;
	ASSERT_EQ_INT(STATUS_ELF_OK, ELF_LDR_Check_Header(&ehdr));
	ehdr.e_type = 2;
	ASSERT_EQ_INT(STATUS_ELF_OK, ELF_LDR_Check_Header(&ehdr));
	ehdr.e_type = 3;
	ASSERT_EQ_INT(STATUS_ELF_OK, ELF_LDR_Check_Header(&ehdr));
	ehdr.e_type = prev;
	ASSERT_EQ_INT(STATUS_ELF_OK, ELF_LDR_Check_Header(&ehdr));

	ehdr.e_machine = 41;
	ASSERT_EQ_INT(STATUS_ELF_FAIL_EHDR_MACHINE, ELF_LDR_Check_Header(&ehdr));
	ehdr.e_machine = 40;

	ehdr.e_version = 2;
	ASSERT_EQ_INT(STATUS_ELF_FAIL_EHDR_VERSION, ELF_LDR_Check_Header(&ehdr));
	ehdr.e_version = 1;

	ASSERT_EQ_INT(ehdr.e_phoff, sizeof(Elf32_Ehdr));
	ehdr.e_phoff = sizeof(Elf32_Ehdr) + 1;
	ASSERT_EQ_INT(STATUS_ELF_FAIL_EHDR_OFFSET_PHDR, ELF_LDR_Check_Header(&ehdr));
	ehdr.e_phoff = sizeof(Elf32_Ehdr);

	ASSERT_EQ_INT(ehdr.e_phentsize, sizeof(Elf32_Phdr));
	ehdr.e_phentsize = sizeof(Elf32_Phdr) + 1;
	ASSERT_EQ_INT(STATUS_ELF_FAIL_EHDR_SIZE_PHDR, ELF_LDR_Check_Header(&ehdr));
	ehdr.e_phentsize = sizeof(Elf32_Phdr);

	ASSERT_EQ_INT(ehdr.e_shentsize, sizeof(Elf32_Shdr));
	ehdr.e_shentsize = sizeof(Elf32_Shdr) + 1;
	ASSERT_EQ_INT(STATUS_ELF_FAIL_EHDR_SIZE_SHDR, ELF_LDR_Check_Header(&ehdr));
	ehdr.e_shentsize = sizeof(Elf32_Shdr);

	DL_FsCloseFile(file_handle);
}

EP3_INTERNAL void test_ELF_LDR_Check_Flavor(void) {
	Elf32_Ehdr ehdr;

	DL_FS_HANDLE_T file_handle;
	DL_FS_SIZE_T file_size;
	ASSERT_EQ_INT(STATUS_FST_OK, FS_Check_Open_File(
		&file_handle, &file_size,
		FS_FILE_SIZE_TOO_SMALL, FS_FILE_SIZE_TOO_LARGE,
		DL_FS_READ_MODE, L"elf_ale/hello.elf"
	));
	ASSERT_TRUE(file_handle != DL_FS_HANDLE_INVALID);
	DL_FS_COUNT_T read_elements_count;
	ASSERT_EQ_INT(DL_FS_RESULT_SUCCESS, DL_FsReadFile(
		&ehdr, sizeof(Elf32_Ehdr), 1, file_handle, &read_elements_count
	));
	ASSERT_EQ_INT(1, read_elements_count);

	ASSERT_EQ_INT(STATUS_ELF_OK, ELF_LDR_Check_Header(&ehdr));

	ASSERT_EQ_INT(ELF_UNK, ELF_LDR_Check_Flavor(NULL));

	ASSERT_EQ_INT(ELF_EP3, ELF_LDR_Check_Flavor(&ehdr));

	DL_FsCloseFile(file_handle);
}

EP3_INTERNAL void test_ELF_LDR_Jump_To(void) {
	EXEC_ARGS_T args = { 0 };

	ASSERT_EQ_INT(STATUS_EP3_OK, ELF_LDR_Jump_To(&args));

	memcpy(args.largs.fpath, L"elf_ale/hello.elf", sizeof(WCHAR) * 18);
	ASSERT_EQ_INT(STATUS_EP3_OK, ELF_LDR_Jump_To(&args));
}

EP3_INTERNAL void test_EP3_API_ELF_Load(void) {
	ASSERT_NOT_NULL(BSG_Base_Global_Host(FALSE));

	LOAD_ARGS_T args = { 0 };
	memcpy(args.fpath, L"elf_ale/hello.elf", sizeof(WCHAR) * 18);
	args.load_mode = LOAD_MODE_ALLOC;
	args.register_it = TRUE;

	ASSERT_EQ_INT(STATUS_ELF_FAIL_ARGS_NULL, EP3_API_ELF_Load(NULL));

	ASSERT_EQ_INT(STATUS_ELF_OK, EP3_API_ELF_Load(&args));

	ASSERT_NULL(BSG_Base_Global_Host(TRUE));
}

EP3_INTERNAL void test_EP3_API_ELF_Free(void) {

}

EP3_INTERNAL void test_P2K_EP3_ELF_Loader(void) {
	RUN_TEST(test_ELF_LDR_Check_Header);
	RUN_TEST(test_ELF_LDR_Check_Flavor);

	RUN_TEST(test_ELF_LDR_Jump_To);

	RUN_TEST(test_EP3_API_ELF_Load);
	RUN_TEST(test_EP3_API_ELF_Load);
}

int main(void) {
	test_P2K_EP3_ELF_Loader();
	return RESULT_OK;
}
