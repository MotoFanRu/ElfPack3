#include <P2K_SDK_Base.h>
#include <P2K_DL_File_System.h>

#include <P2K_Logger.h>

#include <P2K_EP3_Base.h>
#include <P2K_EP3_Args.h>
#include <P2K_EP3_Memory.h>
#include <P2K_EP3_Events.h>
#include <P2K_EP3_CFG_Config.h>
#include <P2K_EP3_File_System.h>
#include <P2K_EP3_Exec_Manager.h>
#include <P2K_EP3_ELF.h>
#include <P2K_EP3_ELF_SO_Loader.h>
#include <P2K_EP3_ELF_Loader.h>

#if defined(FTR_LITTLE_ENDIAN)
	#define ELF_LDR_ARM_PLT_THUMB_BRIDGE_WORD                      0xE7FD4778
#endif /* FTR_LITTLE_ENDIAN */

#if defined(FTR_BIG_ENDIAN)
	#define ELF_LDR_ARM_PLT_THUMB_BRIDGE_WORD                      0x4778E7FD
#endif /* FTR_BIG_ENDIAN */

EP3_EXTERNAL EP3_STATUS_T ELF_LDR_Check_Header(const Elf32_Ehdr *ehdr) {
	P();

	if (IS_NULL(ehdr)) {
		P();
		return STATUS_ELF_FAIL_ARGS_NULL;
	}

	if (
		(ehdr->e_ident[EI_MAG0] != ELFMAG0) ||
		(ehdr->e_ident[EI_MAG1] != ELFMAG1) ||
		(ehdr->e_ident[EI_MAG2] != ELFMAG2) ||
		(ehdr->e_ident[EI_MAG3] != ELFMAG3)
	) {
		D(
			"[EP3 ELF E]: Wrong Magic: 0x%08X, should be 0x7F454C46 (.ELF).\n",
			(UINT32) *((UINT32 *) ehdr->e_ident)
		);
		return STATUS_ELF_FAIL_EHDR_MAGIC;
	}

	if (ehdr->e_ident[EI_CLASS] != ELFCLASS32) {
		D(
			"[EP3 ELF E]: Wrong Bitness: %d, should be 1 (32-bit).\n",
			(INT32) ehdr->e_ident[EI_CLASS]
		);
		return STATUS_ELF_FAIL_EHDR_BITNESS;
	}

#if defined(FTR_LITTLE_ENDIAN)
	if (ehdr->e_ident[EI_DATA] != ELFDATA2LSB) {
		D(
			"[EP3 ELF E]: Wrong Endianness: %d, should be 1 (LE).\n",
			(INT32) ehdr->e_ident[EI_DATA]
		);
		return STATUS_ELF_FAIL_EHDR_ENDIANNESS;
	}
#endif

#if defined(FTR_BIG_ENDIAN)
	if (ehdr->e_ident[EI_DATA] != ELFDATA2MSB) {
		D(
			"[EP3 ELF E]: Wrong Endianness: %d, should be 2 (BE).\n",
			(INT32) ehdr->e_ident[EI_DATA]
		);
		return STATUS_ELF_FAIL_EHDR_ENDIANNESS;
	}
#endif

	if (ehdr->e_ident[EI_VERSION] != EV_CURRENT) {
		D(
			"[EP3 ELF E]: Wrong Version: %d, should be 1 (Current).\n",
			(INT32) ehdr->e_ident[EI_VERSION]
		);
		return STATUS_ELF_FAIL_EHDR_VERSION;
	}

	if (ehdr->e_ident[EI_OSABI] != ELFOSABI_SYSV) {
		D(
			"[EP3 ELF E]: Wrong ABI: %d, should be 0 (Sys V)\n",
			(INT32) ehdr->e_ident[EI_OSABI]
		);
		return STATUS_ELF_FAIL_EHDR_ABI;
	}

	if (ehdr->e_ident[EI_ABIVERSION] != ELFABIVERSION_NONE) {
		D(
			"[EP3 ELF E]: Wrong ABI Version: %d, should be 0 (None)\n",
			(INT32) ehdr->e_ident[EI_ABIVERSION]
		);
		return STATUS_ELF_FAIL_EHDR_ABI_VERSION;
	}

	// TODO: Should it be not set for M-CORE ELFs? #if defined(FTR_ARM) #endif
	if ((ehdr->e_type != ET_REL) && (ehdr->e_type != ET_EXEC) && (ehdr->e_type != ET_DYN)) {
		D(
			"[EP3 ELF E]: Wrong Type: %d, should be 1, 2, 3 (Relocatable, Executable, Shared).\n",
			(INT32) ehdr->e_type
		);
		return STATUS_ELF_FAIL_EHDR_TYPE;
	}

#if defined(FTR_ARM)
	if (ehdr->e_machine != EM_ARM) {
		D(
			"[EP3 ELF E]: Wrong Machine: %d, should be 40 (ARM).\n",
			(INT32) ehdr->e_machine
		);
		return STATUS_ELF_FAIL_EHDR_MACHINE;
	}
#endif

#if defined(FTR_MCORE)
	if (ehdr->e_machine != EM_RCE) {
		D(
			"[EP3 ELF E]: Wrong Machine: %d, should be 39 (M-CORE).\n",
			(INT32) ehdr->e_machine
		);
		return STATUS_ELF_FAIL_EHDR_MACHINE;
	}
#endif

	if (ehdr->e_version != EV_CURRENT) {
		D(
			"[EP3 ELF E]: Wrong Version: %d, should be 1 (Current).\n",
			(INT32) ehdr->e_version
		);
		return STATUS_ELF_FAIL_EHDR_VERSION;
	}

	if (ehdr->e_ehsize != sizeof(Elf32_Ehdr)) {
		D(
			"[EP3 ELF E]: Wrong Header Size: %d != %d\n",
			(INT32) ehdr->e_ehsize, (INT32) sizeof(Elf32_Ehdr)
		);
		return STATUS_ELF_FAIL_EHDR_SIZE;
	}

	/*
	 * EXL, 15-Nov-2026:
	 *
	 * Program header table must follow the ELF header directly.
	 */
	if (ehdr->e_phoff != sizeof(Elf32_Ehdr)) {
		D(
			"[EP3 ELF E]: Wrong Program Header Offset: 0x%08X != 0x%08X\n",
			(UINT32) ehdr->e_phoff, (UINT32) sizeof(Elf32_Ehdr)
		);
		return STATUS_ELF_FAIL_EHDR_OFFSET_PHDR;
	}

	if (ehdr->e_phentsize != sizeof(Elf32_Phdr)) {
		D(
			"[EP3 ELF E]: Wrong Program Header Size: %d != %d\n",
			(INT32) ehdr->e_phentsize, (INT32) sizeof(Elf32_Phdr)
		);
		return STATUS_ELF_FAIL_EHDR_SIZE_PHDR;
	}

	if (ehdr->e_shentsize != sizeof(Elf32_Shdr)) {
		D(
			"[EP3 ELF E]: Wrong Section Header Size: %d != %d\n",
			(INT32) ehdr->e_shentsize, (INT32) sizeof(Elf32_Shdr)
		);
		return STATUS_ELF_FAIL_EHDR_SIZE_SHDR;
	}

	D("[EP3 ELF D]:  e_type=0x%04X\n", ehdr->e_type);
	D("[EP3 ELF D]:  e_entry=0x%08X\n", ehdr->e_entry);
	D("[EP3 ELF D]:  e_phoff=0x%08X\n", ehdr->e_phoff);
	D("[EP3 ELF D]:  e_phnum=0x%04X\n", ehdr->e_phnum);
	D("[EP3 ELF D]:  e_shoff=0x%08X\n", ehdr->e_shoff);
	D("[EP3 ELF D]:  e_shnum=0x%04X\n", ehdr->e_shnum);

	return STATUS_ELF_OK;
}

EP3_EXTERNAL ELF_FLAVOR_T ELF_LDR_Check_Flavor(const Elf32_Ehdr *ehdr) {
	P();

	if (IS_NULL(ehdr)) {
		P();
		return ELF_UNK;
	}

#if defined(FTR_ARM)
	if (ehdr->e_flags == 0x0200001E) {
		return ELF_EP1;
	}
	if (ehdr->e_flags == 0x05000002) {
		return ELF_EP2;
	}
	if (ehdr->e_flags == 0x05000200) {
		return ELF_EP3;
	}
#endif

	// TODO: Proper determining of MCORE EM1, EM2, EM3 (EP3) elfs?

	return ELF_UNK;
}

EP3_INTERNAL UINT32 ELF_LDR_Calc_Size(ADDR *addr, const Elf32_Phdr *phdrs, const Elf32_Ehdr *ehdr) {
	P();

	if (IS_NULL(addr) || IS_NULL(phdrs) || IS_NULL(ehdr)) {
		P();
		return 0;
	}
	*addr = NULL_ADDR;

	Elf32_Addr upper_addr = 0;
	Elf32_Addr virt_base = UINT32_MAX;

	for (UINT32 i = 0; i < ehdr->e_phnum; ++i) {
		const Elf32_Phdr *phdr = &phdrs[i];

		D("[EP3 ELF D]: phdr #%d", (INT32) i);
		D("[EP3 ELF D]:  p_type=0x%08X\n", (UINT32) phdr->p_type);
		D("[EP3 ELF D]:  p_vaddr=0x%08X\n", (UINT32) phdr->p_vaddr);
		D("[EP3 ELF D]:  p_memsz=0x%08X\n", (UINT32) phdr->p_memsz);

		if (phdr->p_type == PT_LOAD) {
			if (phdr->p_vaddr < virt_base) {
				virt_base = phdr->p_vaddr;
			}
			if ((phdr->p_vaddr + phdr->p_memsz) > upper_addr) {
				upper_addr = phdr->p_vaddr + phdr->p_memsz;
			}
		}
	}

	if (virt_base == UINT32_MAX) {
		return 0;
	}

	*addr = virt_base;

	return (upper_addr - virt_base);
}

EP3_EXTERNAL EP3_STATUS_T ELF_LDR_DYN_Link(ELF_DYN_T *dyn, const WCHAR *dpath) {
	P();

	if (IS_NULL(dyn)) {
		P();
		return STATUS_ELF_FAIL_ARGS_NULL;
	}

	EP3_STATUS_T ret_status;

	if (dyn->needed_cnt > 0) {
		ret_status = ELF_ESO_Process_Needed(dyn, dpath);
		if (ret_status != STATUS_ESO_OK) {
			L("[EP3 ELF W]: %s\n", "Some DT_NEEDED lib failed to load!");
			// TODO: Should I return error there?
		}
	}

#if defined(FTR_ARM)
	const Elf32_Addr phys_base = dyn->phys_base;
	const Elf32_Addr virt_base = dyn->virt_base;

	D("[EP3 ELF D]: %s\n", "Relocs!");
	D("[EP3 ELF D]:  DT_REL=0x%08X\n", (UINT32) dyn->dyn_tags[DT_REL]);
	D("[EP3 ELF D]:  DT_RELSZ=%d\n", (INT32) dyn->dyn_tags[DT_RELSZ]);

	// EXL, 30-Oct-2026: Apply "R_ARM_RABS32"/"R_ARM_RELATIVE" base relocations and
	//   resolve "R_ARM_ABS32"/"R_ARM_GLOB_DAT" symbols via DEF lib and .so providers.
	if (IS_NOT_ZERO(dyn->dyn_tags[DT_REL])) {
		const Elf32_Rel *rel_tbl = (Elf32_Rel *) (phys_base + dyn->dyn_tags[DT_REL] - virt_base);

		for (UINT32 j = 0; j * sizeof(Elf32_Rel) < dyn->dyn_tags[DT_RELSZ]; j++) {
			// EXL, 30-Oct-2026: Only last byte of UINT32 r_info is relType.
			const Elf32_Word rel_type = ELF32_R_TYPE(rel_tbl[j].r_info);

			D("[EP3 ELF D]: Reloc: %02d\n", (INT32) j);
			D("[EP3 ELF D]:  type=%d\n", (INT32) rel_type);
			D("[EP3 ELF D]:  offset=0x%08X\n", (UINT32) rel_tbl[j].r_offset);

			if ((rel_type == R_ARM_RABS32) || (rel_type == R_ARM_RELATIVE)) {
				Elf32_Addr *rel_addr = (Elf32_Addr *) (phys_base + rel_tbl[j].r_offset - virt_base);

				D(
					"[EP3 ELF D]: 0x%08X => 0x%08X (R_ARM_RABS32|R_ARM_RELATIVE)\n",
					(UINT32) *rel_addr,
					(UINT32) (*rel_addr + phys_base - virt_base)
				);

				*rel_addr += phys_base - virt_base;
			} else if ((rel_type == R_ARM_ABS32) || (rel_type == R_ARM_GLOB_DAT)) {
				Elf32_Addr *rel_addr = (Elf32_Addr *) (phys_base + rel_tbl[j].r_offset - virt_base);
				const Elf32_Addr rel_addr_old = *rel_addr;
				const INT32 sym_idx = (INT32) ELF32_R_SYM(rel_tbl[j].r_info);
				const char *sym_str = &dyn->str_table[dyn->sym_table[sym_idx].st_name];

				// EXL, 30-Oct-2026: Point symbol to the module image base if it was not
				//   found in the DEF library or .so providers. Workaround is here.
				*rel_addr = phys_base - virt_base;


				ADDR sym_addr;
				ret_status = ELF_ESO_Sym_Resolve(&sym_addr, sym_str);
				if (ret_status == STATUS_ESO_OK) {
					*rel_addr = sym_addr;
				} else {
					// TODO: Should I return error there?
				}

				D(
					"[EP3 ELF D]: 0x%08X => 0x%08X (R_ARM_ABS32|R_ARM_GLOB_DAT)\n",
					(UINT32) rel_addr_old,
					(UINT32) *rel_addr
				);
			} else {
				D("[EP3 ELF D]: Unknown Reloc: %02d\n", (INT32) j);
				D("[EP3 ELF D]:  type=%d\n", (INT32) rel_type);
				D("[EP3 ELF D]:  offset=0x%08X\n", (UINT32) rel_tbl[j].r_offset);

				// TODO: Should I return error there?
			}
		}
	}

	// TODO: Can it merged to loop above without logic break?

	// EXL, 30-Oct-2026: DT_JMPREL symbols handling. The GCC uses DT_JMPREL + DT_SYMTAB/DT_STRTAB
	//   instead of SHT_SYMTAB/SHT_STRTAB sections. Iterate over "R_ARM_JUMP_SLOT" relocations
	//   in '.rel.plt' section and patch the PLT jump table at runtime.
	if (IS_NOT_ZERO(dyn->dyn_tags[DT_JMPREL])) {
		const Elf32_Rel *rel_tbl = (Elf32_Rel *) (phys_base + dyn->dyn_tags[DT_JMPREL] - virt_base);

		// EXL, 30-Oct-2026: This is a pointer to the first jump in the PLT jump table:
		// E5 2D E0 04 E5 9F E0 04 E0 8F E0 0E E5 BE F0 08 00 00 00 D0 47 78 E7 FD E2 8F C6 00 E2 8C CA 00 E5 BC F0 C0
		// |    0     |     1     |     2     |     3     |     4     |  5  |  5  |^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^
		Elf32_Addr *plt_jump_tbl_ptr = (Elf32_Addr *) (
			phys_base + *((Elf32_Word *) (phys_base + rel_tbl[0].r_offset - virt_base)) - virt_base
		);
		// EXL, 30-Oct-2026: It has 4778E7FD opcode in Thumb after 4 .plt bytes? If yes, just skip it.
		plt_jump_tbl_ptr += ((*(plt_jump_tbl_ptr + 5)) == ELF_LDR_ARM_PLT_THUMB_BRIDGE_WORD) ? 6 : 5;

		for (UINT32 i = 0; i < dyn->dyn_tags[DT_PLTRELSZ] / sizeof(Elf32_Rel); ++i) {
			Elf32_Word *plt_entry = plt_jump_tbl_ptr;
			if (*plt_entry == ELF_LDR_ARM_PLT_THUMB_BRIDGE_WORD) {
				++plt_entry;
			}
			plt_jump_tbl_ptr = plt_entry + 3;

			const Elf32_Word rel_type = ELF32_R_TYPE(rel_tbl[i].r_info);
			if (rel_type != R_ARM_JUMP_SLOT) {
				D("[EP3 ELF D]: Unsupported PLT reloc: %02d\n", i);
				D("[EP3 ELF D]:  type=%d\n", (INT32) rel_type);
				D("[EP3 ELF D]:  offset=0x%08X\n", (UINT32) rel_tbl[i].r_offset);
				continue;
			}

			const INT32 sym_idx = (INT32) ELF32_R_SYM(rel_tbl[i].r_info);
			const char *sym_str = &dyn->str_table[dyn->sym_table[sym_idx].st_name];

			ADDR ldr_st_addr;
			ret_status = ELF_ESO_Sym_Resolve(&ldr_st_addr, sym_str);
			if (ret_status != STATUS_ESO_OK) {
				L("[EP3 ELF W]: Missing symbol: %s\n", sym_str);
				// TODO: Should I return error there?
				continue;
			}

			// These are native-endian instruction words, matching the ELF endianness
			// validated when loading the image on both little- and big-endian targets.
			const Elf32_Word old_ins_0 = plt_entry[0];
			const Elf32_Word old_ins_1 = plt_entry[1];
			const Elf32_Word old_ins_2 = plt_entry[2];
			UNUSED(old_ins_0);
			UNUSED(old_ins_1);
			UNUSED(old_ins_2);

			// add ip, pc, #0, #12    =>   ldr ip, [pc]
			// add ip, ip, #0, #20    =>   bx ip
			// ldr pc, [ip, #0xc0]!   =>   10 00 00 00 (function address)
			plt_entry[0] = 0xE59FC000;
			plt_entry[1] = 0xE12FFF1C;
			plt_entry[2] = ldr_st_addr;

			D(
				"[EP3 ELF D]: => PLT Patch: %08X: %08X %08X %08X => %08X %08X %08X\n",
				(UINT32) plt_entry,
				(UINT32) old_ins_0, (UINT32) old_ins_1, (UINT32) old_ins_2,
				(UINT32) plt_entry[0], (UINT32) plt_entry[1], (UINT32) plt_entry[2]
			);

			*((Elf32_Word *) (phys_base + rel_tbl[i].r_offset - virt_base)) = ldr_st_addr;
		}
	}
#endif

#if defined(FTR_MCORE)
		const Elf32_Word rela_size = dyn->dyn_tags[DT_RELASZ];
	if (IS_ZERO(dyn->dyn_tags[DT_RELA])) {
		P();
		if (IS_ZERO(rela_size)) {
			P();
			return STATUS_ELF_OK;
		}
		return STATUS_ELF_FAIL_RELA_SIZE;
	}
	if (IS_NOT_ZERO(rela_size % sizeof(Elf32_Rela))) {
		L("[EP3 ELF E]: Invalid M-CORE RELA size: %d\n", rela_size);
		return STATUS_ELF_FAIL_RELA_SIZE;
	}

	const Elf32_Rela *rela_table = (Elf32_Rela *) (dyn->phys_base + dyn->dyn_tags[DT_RELA] - dyn->virt_base);
	const UINT32 rela_count = rela_size / sizeof(Elf32_Rela);
	const Elf32_Addr base_delta = dyn->phys_base - dyn->virt_base;

	for (UINT32 i = 0; i < rela_count; ++i) {
		const Elf32_Rela *rela = &rela_table[i];
		const Elf32_Word rel_type = ELF32_R_TYPE(rela->r_info);
		Elf32_Addr *rel_addr = (Elf32_Addr *) (dyn->phys_base + rela->r_offset - dyn->virt_base);

		D("[EP3 ELF D]: Reloc: %02d\n", (INT32) i);
		D("[EP3 ELF D]:  type=%d\n", (INT32) rel_type);
		D("[EP3 ELF D]:  addr=0x%08X\n", (UINT32) rel_addr);

		if (rel_type == R_MCORE_RELATIVE) {
			D(
				"[EP3 ELF D]: 0x%08X => 0x%08X (R_MCORE_RELATIVE)\n",
				(UINT32) *rel_addr,
				(UINT32) (base_delta + rela->r_addend)
			);

			*rel_addr = base_delta + rela->r_addend;
			continue;
		}

		if ((rel_type == R_MCORE_ADDR32) || (rel_type == R_MCORE_GLOB_DAT)) {
			const UINT32 sym_idx = ELF32_R_SYM(rela->r_info);
			const Elf32_Sym *sym = &dyn->sym_table[sym_idx];
			ADDR sym_addr;

			if (sym->st_shndx == SHN_ABS) {
				const char *sym_str = &dyn->str_table[sym->st_name];
				ret_status = ELF_ESO_Sym_Resolve(&sym_addr, sym_str);
				if (ret_status != STATUS_ESO_OK) {
					sym_addr = sym->st_value;
				}
			} else if (sym->st_shndx != SHN_UNDEF) {
				sym_addr = base_delta + sym->st_value;
			} else {
				const char *sym_str = &dyn->str_table[sym->st_name];
				ret_status = ELF_ESO_Sym_Resolve(&sym_addr, sym_str);
				if ((ret_status != STATUS_ESO_OK) && (IS_NOT_NULL_ADDR(sym->st_value))) {
					sym_addr = sym->st_value;
				}
				if ((ret_status != STATUS_ESO_OK)) {
					sym_addr = base_delta;
				}
				// TODO: Inspect this thing....
			}

			const Elf32_Addr rel_addr_old = *rel_addr;
			*rel_addr = (rel_type == R_MCORE_ADDR32) ? sym_addr + rela->r_addend : sym_addr;

			D(
				"[EP3 ELF D]: 0x%08X => 0x%08X (R_MCORE_ADDR32|R_MCORE_GLOB_DAT)\n",
				(UINT32) rel_addr_old,
				(UINT32) *rel_addr
			);

			continue;
		}

		D("[EP3 ELF D]: Unknown Reloc: %02d\n", (INT32) i);
		D("[EP3 ELF D]:  type=%d\n", (INT32) rel_type);
		D("[EP3 ELF D]:  offset=0x%08X\n", (UINT32) rel_addr);

		// TODO: Should I return error there?
	}
#endif

	return STATUS_ELF_OK;
}

EP3_EXTERNAL EP3_STATUS_T ELF_LDR_DYN_Load(
	ELF_DYN_T *dyn,
	LOAD_ARGS_T *args,
	const Elf32_Ehdr *ehdr,
	const DL_FS_HANDLE_T file_handle
) {
	P();

	if (IS_NULL(dyn)) {
		P();
		return STATUS_ELF_FAIL_ARGS_NULL;
	}
	if (IS_NULL(args)) {
		P();
		return STATUS_ELF_FAIL_ARGS_NULL;
	}
	args->save_addr = NULL_ADDR;
	args->load_size = 0UL;

	if (IS_NULL(ehdr)) {
		P();
		return STATUS_ELF_FAIL_ARGS_NULL;
	}

	if (IS_ZERO(args->ev_base) || (args->ev_base == AFW_EV_NULL)) {
		args->ev_base = EVT_Request_Base();
	}

	CFG_EXE_T cfg;
	if (CFG_Executable_Load(&cfg, args->fpath) == STATUS_CFG_OK) {
		P();
		args->load_addr = cfg.addr_load;
		args->bit_addr = cfg.addr_bit;
		args->ev_base = cfg.ev_base;
		args->load_mode = (cfg.addr_save) ? LOAD_MODE_CLONE : LOAD_MODE_NONE;
	}

	if (
		(args->load_mode != LOAD_MODE_NONE)  &&
		(args->load_mode != LOAD_MODE_ALLOC) &&
		(args->load_mode != LOAD_MODE_CLONE)
	) {
		P();
		return STATUS_ELF_FAIL_ARGS_WRONG;
	}

	memset(dyn, 0, sizeof(ELF_DYN_T));

	Elf32_Phdr *phdr = MEM_Alloc(sizeof(Elf32_Phdr) * ehdr->e_phnum);
	if (IS_NULL(phdr)) {
		P();
		return STATUS_ELF_FAIL_PHDR_CANT_ALLOCATE;
	}
	L("[EP3 ELF I]: Allocated phdr: %d\n", (INT32) sizeof(Elf32_Phdr) * ehdr->e_phnum);

	DL_FS_RESULT_T ret_fs_status = DL_FsSeekFile(
		file_handle, (DL_FS_SEEK_OFFSET_T) ehdr->e_phoff, DL_FS_SEEK_SET
	);
	if (ret_fs_status != DL_FS_RESULT_SUCCESS) {
		P();
		MEM_Free((void *) phdr);
		return STATUS_ELF_FAIL_PHDR_CANT_SEEK;
	}

	DL_FS_COUNT_T elements_read_count;
	ret_fs_status = DL_FsReadFile(
		phdr, sizeof(Elf32_Phdr), ehdr->e_phnum, file_handle, &elements_read_count
	);
	if ((ret_fs_status != DL_FS_RESULT_SUCCESS) || (elements_read_count != ehdr->e_phnum)) {
		P();
		MEM_Free((void *) phdr);
		return STATUS_ELF_FAIL_PHDR_CANT_READ;
	}

	ADDR virt_base;
	args->load_size = ELF_LDR_Calc_Size(&virt_base, phdr, ehdr);
	if ((args->load_size < MEM_MEMORY_SIZE_TOO_SMALL)) {
		MEM_Free((void *) phdr);
		return STATUS_ELF_FAIL_TOO_SMALL;
	}

	/*
	 * EXL, 15-Nov-2026:
	 *
	 * Если аллокация не нужна, проверим корректность фиксированного адреса для загрузки.
	 */
	if (args->load_mode != LOAD_MODE_ALLOC) {
		P();

		/*
		 * EXL, 15-Nov-2026:
		 *
		 * Мы не можем записать что-то в NULL-адрес.
		 */
		if (IS_NULL_ADDR(args->load_addr)) {
			P();
			MEM_Free((void *) phdr);
			return STATUS_ELF_FAIL_ADDR_NULL;
		}

		/*
		 * EXL, 15-Nov-2026:
		 *
		 * Мы не можем исполнить что-то с адреса, который не выровнен.
		 */
		if (IS_NOT_ZERO(args->load_addr & (ADDR) 3)) {
			P();
			MEM_Free((void *) phdr);
			return STATUS_ELF_FAIL_ADDR_UNALIGNED;
		}
	}

	if (args->load_mode == LOAD_MODE_ALLOC) {
		P();

		args->load_addr = (ADDR) MEM_Alloc(args->load_size);
		if (IS_NULL_ADDR(args->load_addr)) {
			L("[EP3 ELF E]: Cant allocate: %d\n", args->load_size);
			MEM_Free((void *) phdr);
			return STATUS_ELF_FAIL_CANT_ALLOCATE;
		}

		/*
		 * EXL, 15-Nov-2026:
		 *
		 * Так как было исследовано и установлено, что все используемые
		 * аллокаторы возвращают выровненные по 4 байта адреса,
		 * дополнительные манипуляции с аллоцирование большего
		 * объёма (size + 4) и последующим выравниванием памяти не требуются.
		 *
		 *  args->load_mode = (args->load_mode + ((ADDR) 3)) & ~((ADDR) 3);
		 *
		 *  Однако проверку на то что адрес выданный аллокатором выровнен
		 *  всё-таки следует выполнить. Ошибка лучше исключения процессора.
		 */
		if (IS_NOT_ZERO(args->load_addr & (ADDR) 3)) {
			D("[EP3 ELF E]: Address misaligned: " PRI_ADDR "\n", (ADDR) args->load_addr);
			MEM_Free((void *) phdr);
			MEM_Free((void *) args->load_addr);
			args->load_addr = NULL_ADDR;
			return STATUS_ELF_FAIL_ADDR_UNALIGNED;
		}

		L("[EP3 ELF I]: Allocated elf: %d\n", args->load_size);
	}

	/*
	 * EXL, 15-Nov-2026:
	 *
	 * Скопируем и сохраним оригинальный блок памяти по адресу, если это нужно.
	 */
	if (args->load_mode == LOAD_MODE_CLONE) {
		P();

		const ADDR cloned = (ADDR) MEM_Clone((void *) args->load_addr, args->load_size);
		if (IS_NULL_ADDR(cloned)) {
			P();
			MEM_Free((void *) phdr);
			return STATUS_ELF_FAIL_CANT_CLONE_MEMORY;
		}
		args->save_addr = cloned;

		L("[EP3 ELF I]: Cloned: %d\n", args->load_size);
	}

	memset((void *) args->load_addr, 0, args->load_size);

	ADDR phys_base = args->load_addr;
	D("[EP3 ELF D]:  load_size=0x%08X (&d)\n", (UINT32) args->load_size, (INT32) args->load_size);
	D("[EP3 ELF D]:  phys_base=" PRI_ADDR "\n", (ADDR) phys_base);
	D("[EP3 ELF D]:  virt_base=" PRI_ADDR "\n", (ADDR) virt_base);

	// EXL, 30-Oct-2026: Read and deploy the PT_LOAD program segments from ELF to RAM.
	for (UINT32 i = 0; i < ehdr->e_phnum; ++i) {
		Elf32_Phdr *prg_hdr = &phdr[i];

		if (prg_hdr->p_type != PT_LOAD) {
			continue;
		}

		ret_fs_status = DL_FsSeekFile(file_handle, (DL_FS_SEEK_OFFSET_T) prg_hdr->p_offset, DL_FS_SEEK_SET);
		if (ret_fs_status != DL_FS_RESULT_SUCCESS) {
			P();
			FS_Load_Free(args);
			MEM_Free((void *) phdr);
			return STATUS_ELF_FAIL_PHDR_CANT_SEEK;
		}

		D("[EP3 ELF D]: Seg #%d load:\n", (INT32) i);
		D("[EP3 ELF D]:  addr=" PRI_ADDR "\n", (ADDR) (phys_base + prg_hdr->p_vaddr - virt_base));
		D("[EP3 ELF D]:  size=0x%08X (&d)\n", (UINT32) prg_hdr->p_filesz, (INT32) prg_hdr->p_filesz);

		if (prg_hdr->p_filesz > 0) {
			ret_fs_status = DL_FsReadFile(
				(void *) (phys_base + prg_hdr->p_vaddr - virt_base),
				prg_hdr->p_filesz,
				1,
				file_handle,
				&elements_read_count
			);
			if ((ret_fs_status != DL_FS_RESULT_SUCCESS) || (elements_read_count != 1)) {
				P();
				FS_Load_Free(args);
				MEM_Free((void *) phdr);
				return STATUS_ELF_FAIL_PHDR_CANT_READ;
			}
		}
	}

	ADDR dyn_seg = NULL_ADDR;
	for (UINT32 i = 0; i < ehdr->e_phnum; ++i) {
		if (phdr[i].p_type != PT_DYNAMIC) {
			continue;
		}

		// EXL, 30-Oct-2026: For ET_DYN the dynamic segment is already deployed to RAM by PT_LOAD.
		dyn_seg = (ADDR) (phys_base + phdr[i].p_vaddr - virt_base);

		Elf32_Dyn tag;
		UINT32 j = 0;
		do {
			tag = ((Elf32_Dyn *) dyn_seg)[j++];
			// EXL, 31-Oct-2026: DT_NEEDED can repeat, collect every occurrence separately.
			if (tag.d_tag == DT_NEEDED) {
				if (dyn->needed_cnt < ELF_LDR_MAX_DT_NEEDED) {
					dyn->needed_off[dyn->needed_cnt++] = tag.d_val;
				} else {
					L("[EP3 ELF W]: Too many DT_NEEDED entries, max: %d\n", ELF_LDR_MAX_DT_NEEDED);
				}
			} else if (tag.d_tag < ELF_LDR_DYN_TAGS_COUNT) {
				dyn->dyn_tags[tag.d_tag] = tag.d_val;
			}
		} while (tag.d_tag);

		break;
	}

	if (IS_NULL_ADDR(dyn_seg)) {
		L("[EP3 ELF E]: %s\n", "No PT_DYNAMIC seg found.");
		P();
		FS_Load_Free(args);
		MEM_Free((void *) phdr);
		return STATUS_ELF_FAIL_PT_DYNAMIC;
	}

	dyn->virt_base = virt_base;
	dyn->phys_base = phys_base;
	dyn->load_size = args->load_size;
	dyn->sym_table = (Elf32_Sym *) (phys_base + dyn->dyn_tags[DT_SYMTAB] - virt_base);
	dyn->str_table = (char *) (phys_base + dyn->dyn_tags[DT_STRTAB] - virt_base);

	MEM_Free((void *) phdr);
	D("[EP3 ELF D]: Freed phdrs: %d\n", (INT32) (sizeof(Elf32_Phdr) * ehdr->e_phnum));

	EXEC_ARGS_T exec_args = { 0 };
	exec_args.largs = *args;
	EXEC_ARGS_T *p_exec_args = &exec_args;
	if (args->register_it) {
		EP3_STATUS_T ret_status = ECM_Exec_Register(&exec_args);
		if (ret_status != STATUS_ECM_OK) {
			L("[EP3 ELF E]: (ECM_Exec_Register) ret=0x%08X\n", (UINT32) ret_status);
			FS_Load_Free(args);
			return ret_status;
		}

		ret_status = ECM_Exec_Find(&p_exec_args, args->fpath);
		if (ret_status != STATUS_ECM_OK) {
			L("[EP3 ELF E]: (ECM_Exec_Find) ret=0x%08X\n", (UINT32) ret_status);
			ECM_Exec_Unregister(args->fpath);
			return ret_status;
		}
	}

	return STATUS_ELF_OK;
}

EP3_INTERNAL EP3_STATUS_T ELF_LDR_EP3_Load(
	LOAD_ARGS_T *args,
	const Elf32_Ehdr *ehdr,
	const DL_FS_HANDLE_T file_handle
) {
	P();

	if (IS_NULL(args)) {
		P();
		return STATUS_ELF_FAIL_ARGS_NULL;
	}
	if (IS_NULL(ehdr)) {
		P();
		return STATUS_ELF_FAIL_ARGS_NULL;
	}
	if (file_handle == DL_FS_HANDLE_INVALID) {
		P();
		return STATUS_ELF_FAIL_ARGS_WRONG;
	}

	ELF_DYN_T dyn;
	EP3_STATUS_T ret_status = ELF_LDR_DYN_Load(&dyn, args, ehdr, file_handle);
	if (ret_status != STATUS_ELF_OK) {
		L("[EP3 ELF E]: Cannot load ELF, error: 0x%08X\n", (UINT32) ret_status);
		return ret_status;
	}

	ELF_ESO_T *elf_provider = NULL;
	ret_status = ELF_ESO_Register(&elf_provider, &dyn);
	if (ret_status != STATUS_ESO_OK) {
		L("[EP3 ELF E]: Cannot register ELF, error: 0x%08X\n", (UINT32) ret_status);
		return ret_status;
	}

	ret_status = ELF_LDR_DYN_Link(&dyn, args->dpath);
	if (ret_status != STATUS_ELF_OK) {
		ELF_ESO_Unregister(dyn.phys_base);
		L("[EP3 ELF E]: Cannot link ELF, error=0x%08X\n", (UINT32) ret_status);
		return ret_status;
	}

	ret_status = ELF_ESO_Attach_Needed(elf_provider, &dyn);
	if (ret_status != STATUS_ESO_OK) {
		L("[EP3 ELF E]: Cannot attach ELF, error=0x%08X\n", (UINT32) ret_status);
		return ret_status;
	}

	return STATUS_ELF_OK;
}

EP3_INTERNAL EP3_STATUS_T ELF_LDR_Jump_To(EXEC_ARGS_T *args) {
	/*
	 * EXL, 15-Nov-2026:
	 *
	 * Сделаем адрес загрузки нечётным, если это нужно. Это позволит
	 * переключить режим процессора из ARM в Thumb. В случае использования
	 * ARM вместо Thumb или M-CORE этот бит выставлять не имеет смысла.
	 */
	const ADDR jump_addr =
		(args->largs.bit_addr) ?
			(args->largs.load_addr | ((ADDR) 1)) :
			(args->largs.load_addr);

	LU("[EP3 ELF I]: => Run: %s\n", args->largs.fpath);
	L("[EP3 ELF I]:  jump_addr=" PRI_ADDR "\n", (ADDR) jump_addr);

#if !defined(FTR_HOST_BUILD)
	// TODO: Check twice cast there.
	const EP3_ELF_LOADER_FUNC_T jump_func = (const EP3_ELF_LOADER_FUNC_T) jump_addr;

	// TODO: Check cache coherency:
	// 1. On ARM7TDMI-S and M-CORE (von Neumann / unified cache),
	// jumping straight to jump_addr after DL_FsReadFile works out of t
	// he box. On ARM926EJF-S and ARM1136JF-S (Harvard I-cache and D-cache),
	// data written by DL_FsReadFile sits in the D-cache until cleaned,
	// while the I-cache may hold stale instructions from a prior allocation
	// at that address. Make sure you clean D-cache and invalidate
	// I-cache (e.g., via OS/PAL cache APIs or MCR p15, 0, ... if in
	// privileged mode) before calling jump_func(args)
	// on ARM9/ARM11 targets.

	const EP3_STATUS_T jump_ret = jump_func(args);
#else
	const EP3_STATUS_T jump_ret = STATUS_EP3_OK;
#endif /* !FTR_HOST_BUILD */

	L("[EP3 ELF I]:  jump_ret=0x%08X\n", (UINT32) jump_ret);
	return jump_ret;
}


EP3_EXTERNAL EP3_STATUS_T ELF_LDR_Run_Init(const ELF_DYN_T *dyn) {
	P();

	if (IS_NULL(dyn)) {
		P();
		return STATUS_ELF_FAIL_ARGS_NULL;
	}

#if !defined(FTR_HOST_BUILD)
	if (IS_NOT_ZERO(dyn->dyn_tags[DT_INIT])) {
		((void (*) (void)) (dyn->phys_base + dyn->dyn_tags[DT_INIT] - dyn->virt_base))();
	}

	if (IS_NOT_ZERO(dyn->dyn_tags[DT_INIT_ARRAY]) && IS_NOT_ZERO(dyn->dyn_tags[DT_INIT_ARRAYSZ])) {
		void (**init_array) (void) = (void (**) (void)) (
			dyn->phys_base + dyn->dyn_tags[DT_INIT_ARRAY] - dyn->virt_base
		);
		const UINT32 init_cnt = dyn->dyn_tags[DT_INIT_ARRAYSZ] / sizeof(void *);
		for (UINT32 i = 0; i < init_cnt; ++i) {
			init_array[i]();
		}
	}
#endif /* !FTR_HOST_BUILD */

	return STATUS_ELF_OK;
}

EP3_EXTERNAL EP3_STATUS_T ELF_LDR_Run_Fini(const ELF_DYN_T *dyn) {
	P();

	if (IS_NULL(dyn)) {
		P();
		return STATUS_ELF_FAIL_ARGS_NULL;
	}

#if !defined(FTR_HOST_BUILD)
	if (IS_NOT_ZERO(dyn->dyn_tags[DT_FINI_ARRAY]) && IS_NOT_ZERO(dyn->dyn_tags[DT_FINI_ARRAYSZ])) {
		void (**fini_array) (void) = (void (**) (void)) (
			dyn->phys_base + dyn->dyn_tags[DT_FINI_ARRAY] - dyn->virt_base
		);
		const UINT32 fini_cnt = dyn->dyn_tags[DT_FINI_ARRAYSZ] / sizeof(void *);
		for (UINT32 i = fini_cnt; i > 0; --i) {
			fini_array[i - 1]();
		}
	}

	if (IS_NOT_ZERO(dyn->dyn_tags[DT_FINI])) {
		((void (*) (void)) (dyn->phys_base + dyn->dyn_tags[DT_FINI] - dyn->virt_base))();
	}
#endif /* !FTR_HOST_BUILD */

	return STATUS_ELF_OK;
}

EP3_PUBLIC_API EP3_STATUS_T EP3_API_ELF_Load(LOAD_ARGS_T *args) {
	P();

	if (IS_NULL(args)) {
		P();
		return STATUS_ELF_FAIL_ARGS_NULL;
	}

	args->min_size = FS_FILE_SIZE_TOO_SMALL;
	args->max_size = FS_FILE_SIZE_TOO_LARGE;

	DL_FS_HANDLE_T file_handle;
	DL_FS_SIZE_T file_size;
	EP3_STATUS_T ret_status = FS_Check_Open_File(
		&file_handle, &file_size, args->min_size, args->max_size, DL_FS_READ_MODE, args->fpath
	);
	if (ret_status != STATUS_FST_OK) {
		L("[EP3 ELF E]: Cannot open file, ret=0x%08X\n", (UINT32) ret_status);
		return ret_status;
	}
	ret_status = FS_Split_File_Path(args->fname, args->dpath, args->fpath);
	if (ret_status != STATUS_FST_OK) {
		P();
		return ret_status;
	}

	Elf32_Ehdr elf_header;
	DL_FS_COUNT_T read_elements_count;
	const DL_FS_RESULT_T ret_fs_status = DL_FsReadFile(
		&elf_header, sizeof(Elf32_Ehdr), 1, file_handle, &read_elements_count
	);
	if ((ret_fs_status != DL_FS_RESULT_SUCCESS) || (read_elements_count != 1)) {
		P();
		return STATUS_ELF_FAIL_EHDR_READ;
	}

	ret_status = ELF_LDR_Check_Header(&elf_header);
	if (ret_status != STATUS_ELF_OK) {
		L("[EP3 ELF E]: (ELF_LDR_Check_Header) ret=0x%08X\n", (UINT32) ret_status);
		DL_FsCloseFile(file_handle);
		return ret_status;
	}

	const ELF_FLAVOR_T elf_flavor = ELF_LDR_Check_Flavor(&elf_header);
	if (elf_flavor != ELF_EP3) {
		L("[EP3 ELF E]: Wrong ELF Flavor: 0x%02X\n", (UINT8) elf_flavor);
		DL_FsCloseFile(file_handle);
		return STATUS_ELF_FAIL_FLAVOR;
	}

	// TODO: LOAD THING!!!!!!!
	ret_status = ELF_LDR_EP3_Load(args, &elf_header, file_handle);
	if (ret_status != STATUS_ELF_OK) {
		P();
		DL_FsCloseFile(file_handle);
		return ret_status;
	}

	DL_FsCloseFile(file_handle);

	EXEC_ARGS_T *p_exec_args = NULL;
	ret_status = ECM_Exec_Find(&p_exec_args, args->fpath);
	if (ret_status != STATUS_ECM_OK) {
		P();
		return ret_status;
	}

	ret_status = ELF_LDR_Jump_To(p_exec_args);

	if (ret_status != STATUS_EP3_OK) {
		EP3_API_ELF_Free(args);
	}

	return STATUS_ELF_OK;
}

EP3_PUBLIC_API EP3_STATUS_T EP3_API_ELF_Free(LOAD_ARGS_T *args) {
	P();

	if (IS_NULL(args)) {
		P();
		return STATUS_ELF_FAIL_ARGS_NULL;
	}

	EP3_STATUS_T ret_status = ELF_ESO_Unregister(args->load_addr);
	if (ret_status != STATUS_ESO_OK) {
		P();
		return ret_status;
	}

	if (!args->register_it) {
		P();
		ret_status = FS_Load_Free(args);
		if (ret_status != STATUS_FST_OK) {
			P();
			return ret_status;
		}
	}

	if (args->register_it) {
		ret_status = ECM_Exec_Unregister(args->fpath);
		if (ret_status != STATUS_ECM_OK) {
			L("[EP3 ELF E]: (ECM_Exec_Deregister) ret=0x%08X\n", (UINT32) ret_status);
			return ret_status;
		}
	}

	return STATUS_ELF_OK;
}
