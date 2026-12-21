#include <P2K_SDK_Base.h>
#include <P2K_C_Lib.h>
#include <P2K_C_Lib_Portable.h>
#include <P2K_Logger.h>
#include <P2K_DL_File_System.h>
#include <P2K_Hash_Portable.h>
#include <P2K_UIS_Ustring.h>
#include <P2K_UIS_Ustring_Portable.h>

#include <P2K_EP3_Base.h>
#include <P2K_EP3_Memory.h>
#include <P2K_EP3_ELF.h>
#include <P2K_EP3_DEF_Library.h>
#include <P2K_EP3_Config.h>
#include <P2K_EP3_Image_Manager.h>
#include <P2K_EP3_Events.h>
#include <P2K_EP3_ELF_SO_Loader.h>
#include <P2K_EP3_ELF_Loader.h>

#if defined(FTR_LITTLE_ENDIAN)
#define EP3_PLT_THUMB_BRIDGE_WORD 0xE7FD4778
#elif defined(FTR_BIG_ENDIAN)
#define EP3_PLT_THUMB_BRIDGE_WORD 0x4778E7FD
#else
#error "ELF loader target endianness must be defined"
#endif

STATUS EP3_ELF_Flavor(DL_FS_HANDLE_T file_handle, Elf32_Ehdr *elf_header) {
	UNUSED(file_handle);
	UNUSED(elf_header);

#if defined(FTR_ARM)
	if (elf_header->e_flags == 0x0200001E) {
		D("[EP3 ELF]: %s\n", "EP1 ELF loading not implemented yet.");
		return RESULT_FAIL;
	} else if (elf_header->e_flags == 0x05000002) {
		D("[EP3 ELF]: %s\n", "EP2 ELF loading not implemented yet.");
		return RESULT_FAIL;
	} else if (elf_header->e_flags == 0x05000200) {
		D("[EP3 ELF]: %s\n", "EP3 ELF loading is OK!");
		return RESULT_OK;
	}
#elif defined(FTR_MCORE)
	D("[EP3 ELF]: %s\n", "M-CORE ELF loading is OK!");
	return RESULT_OK;
#endif

	return RESULT_OK;
}

STATUS EP3_ELF_Read_Header(DL_FS_HANDLE_T file_handle, Elf32_Ehdr *elf_header) {
	DL_FS_COUNT_T elements_read;

	if (DL_FsReadFile(elf_header, sizeof(Elf32_Ehdr), 1, file_handle, &elements_read) != DL_FS_RESULT_SUCCESS) {
		D("[EP3 ELF]: %s\n", "Cannot Read ELF header.");
		return RESULT_FAIL;
	}
	if (elements_read != 1) {
		D("[EP3 ELF]: elements_read=%d, should be 1.\n", elements_read);
		return RESULT_FAIL;
	}

	if (
		(elf_header->e_ident[EI_MAG0] != ELFMAG0) ||
		(elf_header->e_ident[EI_MAG1] != ELFMAG1) ||
		(elf_header->e_ident[EI_MAG2] != ELFMAG2) ||
		(elf_header->e_ident[EI_MAG3] != ELFMAG3)
	) {
		D("[EP3 ELF]: Wrong ELF header magic: 0x%08X\n", *((UINT32 *) elf_header->e_ident));
		return RESULT_FAIL;
	}

	if (elf_header->e_ident[EI_CLASS] != ELFCLASS32) {
		D("[EP3 ELF]: Wrong bitness: %d, should be 1 (32-bit).\n", elf_header->e_ident[EI_CLASS]);
		return RESULT_FAIL;
	}

#if defined(FTR_LITTLE_ENDIAN)
	if (elf_header->e_ident[EI_DATA] != ELFDATA2LSB) {
		D("[EP3 ELF]: Wrong endianness: %d, should be 1 (little-endian).\n", elf_header->e_ident[EI_DATA]);
		return RESULT_FAIL;
	}
#endif

#if defined(FTR_BIG_ENDIAN)
	if (elf_header->e_ident[EI_DATA] != ELFDATA2MSB) {
		D("[EP3 ELF]: Wrong endianness: %d, should be 2 (big-endian).\n", elf_header->e_ident[EI_DATA]);
		return RESULT_FAIL;
	}
#endif

	if (elf_header->e_ident[EI_VERSION] != EV_CURRENT) {
		D("[EP3 ELF]: Wrong version: %d, should be 1 (current).\n", elf_header->e_ident[EI_VERSION]);
		return RESULT_FAIL;
	}

	if (elf_header->e_ident[EI_OSABI] != ELFOSABI_SYSV) {
		D("[EP3 ELF]: Wrong ABI: %d, should be 0 (ELFOSABI_SYSV).\n", elf_header->e_ident[EI_OSABI]);
		return RESULT_FAIL;
	}

	if (elf_header->e_ident[EI_ABIVERSION] != ELFABIVERSION_NONE) {
		D("[EP3 ELF]: Wrong ABI version: %d, should be 0 (ELFABIVERSION_NONE).\n", elf_header->e_ident[EI_ABIVERSION]);
		return RESULT_FAIL;
	}

#if defined(FTR_ARM)
	if ((elf_header->e_type != ET_REL) && (elf_header->e_type != ET_EXEC) && (elf_header->e_type != ET_DYN)) {
		D("[EP3 ELF]: Wrong ELF type: %d, should be 1, 2, 3 (Relocatable, Executable, Shared).\n", elf_header->e_type);
		return RESULT_FAIL;
	}
#endif

#if defined(FTR_ARM)
	if (elf_header->e_machine != EM_ARM) {
		D("[EP3 ELF]: Wrong machine: %d, should be 40 (ARM).\n", elf_header->e_machine);
		return RESULT_FAIL;
	}
#endif

#if defined(FTR_MCORE)
	if ((elf_header->e_machine != EM_RCE) && (elf_header->e_machine != EM_CSKY)) {
		D("[EP3 ELF]: Wrong machine: %d, should be 39, 252 (M-CORE, C-SKY).\n", elf_header->e_machine);
		return RESULT_FAIL;
	}
#endif

	if (elf_header->e_version != EV_CURRENT) {
		D("[EP3 ELF]: Wrong ELF version: %d, should be 1 (current).\n", elf_header->e_version);
		return RESULT_FAIL;
	}

	if (elf_header->e_ehsize != sizeof(Elf32_Ehdr)) {
		D("[EP3 ELF]: ELF Header size mismatch: %d != %d\n", elf_header->e_ehsize, sizeof(Elf32_Ehdr));
		return RESULT_FAIL;
	}

	// EXL, 30-Oct-2026: Program header table must follow the ELF header directly.
	if (elf_header->e_phoff != sizeof(Elf32_Ehdr)) {
		D("[EP3 ELF]: Wrong program header offset: %d, should be %d.\n", elf_header->e_phoff, sizeof(Elf32_Ehdr));
		return RESULT_FAIL;
	}

	if (elf_header->e_phentsize != sizeof(Elf32_Phdr)) {
		D("[EP3 ELF]: ELF Program Header size mismatch: %d != %d\n", elf_header->e_phentsize, sizeof(Elf32_Phdr));
		return RESULT_FAIL;
	}

	if (elf_header->e_shentsize != sizeof(Elf32_Shdr)) {
		D("[EP3 ELF]: ELF Section Header size mismatch: %d != %d\n", elf_header->e_shentsize, sizeof(Elf32_Shdr));
		return RESULT_FAIL;
	}

	return RESULT_OK;
}

static UINT32 EP3_ELF_Calc_Image(Elf32_Phdr *elf_program_headers, Elf32_Ehdr *elf_header) {
	Elf32_Addr upper_addr = 0;
	Elf32_Addr virtual_base = UINT32_MAX;

	for (UINT16 i = 0; i < elf_header->e_phnum; ++i) {
		Elf32_Phdr *elf_program_header = &elf_program_headers[i];

		D("Program Header #%d:\n", i);
		D("\tp_type=0x%08X\n", elf_program_header->p_type);
		D("\tp_vaddr=0x%08X\n", elf_program_header->p_vaddr);
		D("\tp_memsz=0x%08X\n", elf_program_header->p_memsz);

		if (elf_program_header->p_type == PT_LOAD) {
			if (elf_program_header->p_vaddr < virtual_base) {
				virtual_base = elf_program_header->p_vaddr;
			}
			if ((elf_program_header->p_vaddr + elf_program_header->p_memsz) > upper_addr) {
				upper_addr = elf_program_header->p_vaddr + elf_program_header->p_memsz;
			}
		}
	}

	// EXL, 30-Oct-2026: Guard against ELFs without PT_LOAD segments.
	if (virtual_base == UINT32_MAX) {
		return 0;
	}

	return upper_addr - virtual_base;
}

// EXL, 31-Oct-2026: Shared DYN core used by both ELF and .so loading: deploy PT_LOAD
//   segments, parse the PT_DYNAMIC tags, collect DT_NEEDED entries, load the dependencies
//   (refcounted .so images) and apply architecture-specific relocations.
STATUS EP3_ELF_DYN_Load(
	DL_FS_HANDLE_T file_handle, Elf32_Ehdr *elf_header, const EP3_Image_Cfg_T *image_cfg, EP3_DYN_Context *ctx
) {
	DL_FS_COUNT_T elements_read;

	memset(ctx, 0, sizeof(EP3_DYN_Context));

	Elf32_Phdr *elf_program_headers = MEM_Alloc(sizeof(Elf32_Phdr) * elf_header->e_phnum);
	if (elf_program_headers == NULL) {
		D("[EP3 ELF]: %s\n", "Failed to allocate memory for ELF program headers.");
		return RESULT_FAIL;
	}

	D("[EP3 ELF]: Allocated %d bytes for ELF Program Headers.\n", sizeof(Elf32_Phdr) * elf_header->e_phnum);

	if (DL_FsFSeekFile(file_handle, (DL_FS_SEEK_OFFSET_T) elf_header->e_phoff, DL_FS_SEEK_SET) != DL_FS_RESULT_SUCCESS) {
		D("[EP3 ELF]: Cannot SEEK to: 0x%08X\n", elf_header->e_phoff);
		MEM_Free(elf_program_headers);
		return RESULT_FAIL;
	}

	if (
		DL_FsReadFile(
			elf_program_headers, sizeof(Elf32_Phdr), elf_header->e_phnum, file_handle, &elements_read
		) != DL_FS_RESULT_SUCCESS
	) {
		D("[EP3 ELF]: %s\n", "Failed to read ELF program headers.");
		MEM_Free(elf_program_headers);
		return RESULT_FAIL;
	}
	if (elements_read != elf_header->e_phnum) {
		D("[EP3 ELF]: elements_read=%d, should be %d.\n", elements_read, elf_header->e_phnum);
		MEM_Free(elf_program_headers);
		return RESULT_FAIL;
	}

	UINT32 mem_needed = EP3_ELF_Calc_Image(elf_program_headers, elf_header);
	if (mem_needed <= MEMORY_SIZE_TOO_SMALL) {
		D("[EP3 ELF]: Image size is too small: %d, should be > %d.\n", mem_needed, MEMORY_SIZE_TOO_SMALL);
		MEM_Free(elf_program_headers);
		return RESULT_FAIL;
	}

	Elf32_Addr virtual_base = UINT32_MAX;
	for (UINT16 i = 0; i < elf_header->e_phnum; ++i) {
		if (
			(elf_program_headers[i].p_type == PT_LOAD) &&
			(elf_program_headers[i].p_vaddr < virtual_base)
		) {
			virtual_base = elf_program_headers[i].p_vaddr;
		}
	}

	// EXL, 31-Oct-2026: Fixed load_address (e.g. IRAM, ~10x faster execution): deploy at
	//   "load_address" instead of the allocator. Save the original block of the image
	//   size to the heap (restored on unload), unless "leave_it" is set. A missing/zero/
	//   misaligned address or a failed save allocation falls back to the allocator.
	UINT32 *mem_base = NULL;
	if (
		(image_cfg != NULL) &&
		(image_cfg->load_addr != 0) &&
		((image_cfg->load_addr & 0x3) == 0)
	) {
		mem_base = (UINT32 *) image_cfg->load_addr;

		if (image_cfg->save_mem) {
			ctx->saved_copy = MEM_Alloc(mem_needed);
			if (ctx->saved_copy == NULL) {
				D("[EP3 ELF]: Failed to allocate %d bytes for the original block copy.\n", mem_needed);
				D("[EP3 ELF]: %s\n", "Falling back to the system allocator.");
				mem_base = NULL;
			} else {
				UINT8 *save = (UINT8 *) ctx->saved_copy;
				UINT8 *orig = (UINT8 *) mem_base;
				for (UINT32 i = 0; i < mem_needed; ++i) {
					save[i] = orig[i];
				}
				ctx->fixed_load = 1;
				D("[EP3 ELF]: Saved original block 0x%08X (%d bytes) to 0x%08X.\n", mem_base, mem_needed, ctx->saved_copy);
			}
		} else {
			ctx->fixed_load = 1;
			D("[EP3 ELF]: %s\n", "leave_it is set, the original block is not saved.");
		}
	}

	if (mem_base == NULL) {
		mem_base = MEM_Alloc(mem_needed);
		if (mem_base == NULL) {
			D("[EP3 ELF]: Failed to allocate %d bytes.\n", mem_needed);
			MEM_Free(elf_program_headers);
			return RESULT_FAIL;
		}
		memset(mem_base, 0x00, mem_needed);
	}

	Elf32_Addr phys_base = (Elf32_Addr) mem_base;

	D("[EP3 ELF]: %s\n", "Finished Analysis:");
	D("\tvirtual_base=0x%08X\n", virtual_base);
	D("\tmem_needed=0x%08X (%d)\n", mem_needed, mem_needed);
	D("\tphys_base=0x%08X\n", phys_base);

	// EXL, 30-Oct-2026: Read and deploy the PT_LOAD program segments from ELF to RAM.
	for (UINT16 i = 0; i < elf_header->e_phnum; ++i) {
		Elf32_Phdr *elf_program_header = &elf_program_headers[i];

		if (elf_program_header->p_type != PT_LOAD) {
			continue;
		}

		if (
			DL_FsFSeekFile(
				file_handle, (DL_FS_SEEK_OFFSET_T) elf_program_header->p_offset, DL_FS_SEEK_SET
			) != DL_FS_RESULT_SUCCESS
		) {
			D("[EP3 ELF]: Cannot SEEK to segment #%d offset 0x%08X.\n", i, elf_program_header->p_offset);
			goto fail_free_image;
		}

		D("[EP3 ELF]: Segment #%d loading 0x%08X 0x%08X\n", i, phys_base + elf_program_header->p_vaddr - virtual_base, elf_program_header->p_filesz);

		if (elf_program_header->p_filesz > 0) {
			if (
				DL_FsReadFile(
					(void *) (phys_base + elf_program_header->p_vaddr - virtual_base),
					elf_program_header->p_filesz, 1, file_handle, &elements_read
				) != DL_FS_RESULT_SUCCESS
			) {
				D("[EP3 ELF]: Failed to read segment #%d from ELF.\n", i);
				goto fail_free_image;
			}
			if (elements_read != 1) {
				D("[EP3 ELF]: Segment #%d: elements_read=%d, should be 1.\n", i, elements_read);
				goto fail_free_image;
			}
		}
	}

	// EXL, 30-Oct-2026: Process the PT_DYNAMIC segment and collect its dynamic tags.
	Elf32_Addr dyn_segment = 0;

	for (UINT16 i = 0; i < elf_header->e_phnum; ++i) {
		if (elf_program_headers[i].p_type != PT_DYNAMIC) {
			continue;
		}

		// EXL, 30-Oct-2026: For ET_DYN the dynamic segment is already deployed to RAM by PT_LOAD.
		dyn_segment = phys_base + elf_program_headers[i].p_vaddr - virtual_base;

		Elf32_Dyn tag;
		UINT32 j = 0;
		do {
			tag = ((Elf32_Dyn *) dyn_segment)[j++];
			// EXL, 31-Oct-2026: DT_NEEDED can repeat, collect every occurrence separately.
			if (tag.d_tag == DT_NEEDED) {
				if (ctx->needed_cnt < EP3_SO_MAX_NEEDED) {
					ctx->needed_off[ctx->needed_cnt++] = tag.d_val;
				} else {
					D("[EP3 ELF]: Too many DT_NEEDED entries, max %d.\n", EP3_SO_MAX_NEEDED);
				}
			} else if (tag.d_tag < EP3_DYN_TAGS_COUNT) {
				ctx->dyn_tags[tag.d_tag] = tag.d_val;
			}
		} while (tag.d_tag);

		break;
	}

	if (dyn_segment == 0) {
		D("[EP3 ELF]: %s\n", "No PT_DYNAMIC segment found.");
		goto fail_free_image;
	}

	ctx->mem_base = (void *) mem_base;
	ctx->mem_size = mem_needed;
	ctx->virtual_base = virtual_base;
	ctx->phys_base = phys_base;
	ctx->sym_table = (Elf32_Sym *) (phys_base + ctx->dyn_tags[DT_SYMTAB] - virtual_base);
	ctx->str_table = (char *) (phys_base + ctx->dyn_tags[DT_STRTAB] - virtual_base);

	MEM_Free(elf_program_headers);
	D("[EP3 ELF]: Freed %d bytes of ELF Program Headers.\n", sizeof(Elf32_Phdr) * elf_header->e_phnum);

	return RESULT_OK;

fail_free_image:
	// EXL, 31-Oct-2026: A fixed load_address block is not owned by the loader, restore
	//   the saved original content instead of freeing it.
	if (ctx->fixed_load) {
		if (ctx->saved_copy != NULL) {
			UINT8 *save = (UINT8 *) ctx->saved_copy;
			UINT8 *orig = (UINT8 *) mem_base;
			for (UINT32 i = 0; i < mem_needed; ++i) {
				orig[i] = save[i];
			}
			MEM_Free(ctx->saved_copy);
			ctx->saved_copy = NULL;
		}
	} else {
		MEM_Free(mem_base);
	}
	MEM_Free(elf_program_headers);
	return RESULT_FAIL;
}

#if defined(FTR_MCORE)
static STATUS EP3_ELF_MCORE_Relocate(EP3_DYN_Context *ctx) {
	Elf32_Word rela_size = ctx->dyn_tags[DT_RELASZ];
	if (ctx->dyn_tags[DT_RELA] == 0) {
		return (rela_size == 0) ? RESULT_OK : RESULT_FAIL;
	}
	if ((rela_size % sizeof(Elf32_Rela)) != 0) {
		D("[EP3 ELF]: Invalid M-CORE RELA size: %d.\n", rela_size);
		return RESULT_FAIL;
	}

	Elf32_Rela *rela_table = (Elf32_Rela *) (
		ctx->phys_base + ctx->dyn_tags[DT_RELA] - ctx->virtual_base
	);
	UINT32 rela_count = rela_size / sizeof(Elf32_Rela);
	UINT32 base_delta = ctx->phys_base - ctx->virtual_base;

	for (UINT32 i = 0; i < rela_count; ++i) {
		Elf32_Rela *rela = &rela_table[i];
		Elf32_Word rel_type = ELF32_R_TYPE(rela->r_info);
		UINT32 *reloc_addr = (UINT32 *) (
			ctx->phys_base + rela->r_offset - ctx->virtual_base
		);

		if (rel_type == R_MCORE_RELATIVE) {
			*reloc_addr = base_delta + rela->r_addend;
			continue;
		}

		if ((rel_type == R_MCORE_ADDR32) || (rel_type == R_MCORE_GLOB_DAT)) {
			UINT32 sym_idx = ELF32_R_SYM(rela->r_info);
			Elf32_Sym *sym = &ctx->sym_table[sym_idx];
			UINT32 sym_addr = 0;

			if (sym->st_shndx == SHN_ABS) {
				const char *sym_str = &ctx->str_table[sym->st_name];
				sym_addr = EP3_Resolve_Symbol(sym_str);
				if (sym_addr == 0) {
					sym_addr = sym->st_value;
				}
			} else if (sym->st_shndx != SHN_UNDEF) {
				sym_addr = base_delta + sym->st_value;
			} else {
				const char *sym_str = &ctx->str_table[sym->st_name];
				sym_addr = EP3_Resolve_Symbol(sym_str);
				if ((sym_addr == 0) && (sym->st_value != 0)) {
					sym_addr = sym->st_value;
				}
				if (sym_addr == 0) {
					sym_addr = base_delta;
				}
			}

			*reloc_addr = (rel_type == R_MCORE_ADDR32) ?
				sym_addr + rela->r_addend : sym_addr;
			continue;
		}

		D("[EP3 ELF]: Unsupported M-CORE relocation #%d: type %d.\n", i, rel_type);
	}

	return RESULT_OK;
}
#endif

// EXL, 31-Oct-2026: Second pass of the DYN core: load DT_NEEDED dependencies (all
//   providers must be registered before this, see the two-pass scheme) and apply
//   ARM REL + JMPREL/PLT or M-CORE RELA relocations.
STATUS EP3_ELF_DYN_Link(EP3_DYN_Context *ctx, const char *dir) {
	// EXL, 31-Oct-2026: Load DT_NEEDED .so dependencies BEFORE relocations, so the
	//   newly loaded libraries are available as symbol providers.
	if (ctx->needed_cnt > 0) {
		if (EP3_SO_Process_Needed(ctx, dir) != RESULT_OK) {
			D("[EP3 ELF]: %s\n", "WARNING! Some DT_NEEDED libraries failed to load.");
		}
	}

#if defined(FTR_MCORE)
	return EP3_ELF_MCORE_Relocate(ctx);
#else
	Elf32_Addr phys_base = ctx->phys_base;
	Elf32_Addr virtual_base = ctx->virtual_base;

	D("[EP3 ELF]: Relocation start\n DT_REL=0x%08X\n DT_RELSZ=%d\n", ctx->dyn_tags[DT_REL], ctx->dyn_tags[DT_RELSZ]);

	// EXL, 30-Oct-2026: Apply "R_ARM_RABS32"/"R_ARM_RELATIVE" base relocations and
	//   resolve "R_ARM_ABS32"/"R_ARM_GLOB_DAT" symbols via DEF lib and .so providers.
	if (ctx->dyn_tags[DT_REL] != 0) {
		Elf32_Rel *rel_table = (Elf32_Rel *) (phys_base + ctx->dyn_tags[DT_REL] - virtual_base);

		for (UINT32 j = 0; j * sizeof(Elf32_Rel) < ctx->dyn_tags[DT_RELSZ]; j++) {
			// EXL, 30-Oct-2026: Only last byte of UINT32 r_info is relType.
			Elf32_Word rel_type = ELF32_R_TYPE(rel_table[j].r_info);

			D(" Reloc #%d\n  Type  %d\n  Off  0x%08X\n", j, rel_type, rel_table[j].r_offset);

			if ((rel_type == R_ARM_RABS32) || (rel_type == R_ARM_RELATIVE)) {
				UINT32 *reloc_addr = (UINT32 *) (phys_base + rel_table[j].r_offset - virtual_base);
				D(" R_ARM_RABS32\n  Old  0x%08X\n  New  0x%08X\n", *reloc_addr, *reloc_addr + phys_base - virtual_base);
				*reloc_addr += phys_base - virtual_base;
			} else if ((rel_type == R_ARM_ABS32) || (rel_type == R_ARM_GLOB_DAT)) {
				UINT32 *reloc_addr = (UINT32 *) (phys_base + rel_table[j].r_offset - virtual_base);
				INT32 sym_idx = (INT32) ELF32_R_SYM(rel_table[j].r_info);
				const char *sym_str = &ctx->str_table[ctx->sym_table[sym_idx].st_name];

				// EXL, 30-Oct-2026: Point symbol to the module image base if it was not
				//   found in the DEF library or .so providers. Workaround is here.
				*reloc_addr = phys_base - virtual_base;

				UINT32 sym_addr = EP3_Resolve_Symbol(sym_str);
				if (sym_addr != 0) {
					*reloc_addr = sym_addr;
				}
			} else {
				D(" UNK Reloc #%d\n  Type  %d\n  Off  0x%08X\n", j, rel_type, rel_table[j].r_offset);
			}
		}
	}

	// EXL, 30-Oct-2026: DT_JMPREL symbols handling. The GCC uses DT_JMPREL + DT_SYMTAB/DT_STRTAB
	//   instead of SHT_SYMTAB/SHT_STRTAB sections. Iterate over "R_ARM_JUMP_SLOT" relocations
	//   in '.rel.plt' section and patch the PLT jump table at runtime.
	if (ctx->dyn_tags[DT_JMPREL] != 0) {
		Elf32_Rel *rel_table = (Elf32_Rel *) (phys_base + ctx->dyn_tags[DT_JMPREL] - virtual_base);

		// EXL, 30-Oct-2026: This is a pointer to the first jump in the PLT jump table:
		// E5 2D E0 04 E5 9F E0 04 E0 8F E0 0E E5 BE F0 08 00 00 00 D0 47 78 E7 FD E2 8F C6 00 E2 8C CA 00 E5 BC F0 C0
		// |    0     |     1     |     2     |     3     |     4     |  5  |  5  |^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^
		Elf32_Addr *plt_jump_tbl_ptr = (Elf32_Addr *) (
			phys_base + *((Elf32_Word *) (phys_base + rel_table[0].r_offset - virtual_base)) - virtual_base
		);
		// EXL, 30-Oct-2026: It has 4778E7FD opcode in Thumb after 4 .plt bytes? If yes, just skip it.
		plt_jump_tbl_ptr += ((*(plt_jump_tbl_ptr + 5)) == EP3_PLT_THUMB_BRIDGE_WORD) ? 6 : 5;

		for (UINT32 i = 0; i < ctx->dyn_tags[DT_PLTRELSZ] / sizeof(Elf32_Rel); ++i) {
			// Each relocation owns one PLT entry, even when its symbol cannot be resolved.
			// Consume an optional Thumb bridge and advance before any path can continue.
			Elf32_Word *plt_entry = plt_jump_tbl_ptr;
			if (*plt_entry == EP3_PLT_THUMB_BRIDGE_WORD) {
				++plt_entry;
			}
			plt_jump_tbl_ptr = plt_entry + 3;

			Elf32_Word rel_type = ELF32_R_TYPE(rel_table[i].r_info);
			if (rel_type != R_ARM_JUMP_SLOT) {
				D("[EP3 ELF]: Unsupported PLT relocation #%d: type %d.\n", i, rel_type);
				continue;
			}

			INT32 sym_idx = (INT32) ELF32_R_SYM(rel_table[i].r_info);
			const char *sym_str = &ctx->str_table[ctx->sym_table[sym_idx].st_name];

			UINT32 ldr_st_addr = EP3_Resolve_Symbol(sym_str);
			if (ldr_st_addr == 0) {
				D("[EP3 ELF]: %s\n", "WARNING! Module can start/execute not correctly!");
				continue;
			}

			// These are native-endian instruction words, matching the ELF endianness
			// validated when loading the image on both little- and big-endian targets.
			Elf32_Word old_insn0 = plt_entry[0];
			Elf32_Word old_insn1 = plt_entry[1];
			Elf32_Word old_insn2 = plt_entry[2];
			UNUSED(old_insn0);
			UNUSED(old_insn1);
			UNUSED(old_insn2);

			// add ip, pc, #0, #12    =>   ldr ip, [pc]
			// add ip, ip, #0, #20    =>   bx ip
			// ldr pc, [ip, #0xc0]!   =>   10 00 00 00 (function address)
			plt_entry[0] = 0xE59FC000;
			plt_entry[1] = 0xE12FFF1C;
			plt_entry[2] = ldr_st_addr;

			D("=> PLT PATCH: %08X: %08X %08X %08X => %08X %08X %08X\n",
				plt_entry, old_insn0, old_insn1, old_insn2,
				plt_entry[0], plt_entry[1], plt_entry[2]
			);

			*((Elf32_Word *) (phys_base + rel_table[i].r_offset - virtual_base)) = ldr_st_addr;
		}
	}

	return RESULT_OK;
#endif
}

// EXL, 31-Oct-2026: DT_INIT + DT_INIT_ARRAY constructors of a module.
void EP3_ELF_Run_Init(const EP3_DYN_Context *ctx) {
	if (ctx->dyn_tags[DT_INIT] != 0) {
#if !defined(FTR_HOST_BUILD)
		((void (*)(void)) (ctx->phys_base + ctx->dyn_tags[DT_INIT] - ctx->virtual_base))();
#endif
	}
	if ((ctx->dyn_tags[DT_INIT_ARRAY] != 0) && (ctx->dyn_tags[DT_INIT_ARRAYSZ] != 0)) {
#if !defined(FTR_HOST_BUILD)
		void (**init_array)(void) = (void (**)(void)) (
			ctx->phys_base + ctx->dyn_tags[DT_INIT_ARRAY] - ctx->virtual_base
		);
		UINT32 init_cnt = ctx->dyn_tags[DT_INIT_ARRAYSZ] / sizeof(void *);
		for (UINT32 i = 0; i < init_cnt; ++i) {
			init_array[i]();

		}
#endif
	}
}

// EXL, 31-Oct-2026: DT_FINI_ARRAY (reverse order) + DT_FINI destructors of a module.
void EP3_ELF_Run_Fini(const EP3_DYN_Context *ctx) {
	if ((ctx->dyn_tags[DT_FINI_ARRAY] != 0) && (ctx->dyn_tags[DT_FINI_ARRAYSZ] != 0)) {
#if !defined(FTR_HOST_BUILD)
		void (**fini_array)(void) = (void (**)(void)) (
			ctx->phys_base + ctx->dyn_tags[DT_FINI_ARRAY] - ctx->virtual_base
		);
		UINT32 fini_cnt = ctx->dyn_tags[DT_FINI_ARRAYSZ] / sizeof(void *);
		for (UINT32 i = fini_cnt; i > 0; --i) {
			fini_array[i - 1]();
		}
#endif
	}
	if (ctx->dyn_tags[DT_FINI] != 0) {
#if !defined(FTR_HOST_BUILD)
		((void (*)(void)) (ctx->phys_base + ctx->dyn_tags[DT_FINI] - ctx->virtual_base))();
#endif
	}
}

static STATUS EP3_ELF_EP3_Load(
	DL_FS_HANDLE_T file_handle,
	const WCHAR *file_path,
	const char *params,
	UINT32 event,
	Elf32_Ehdr *elf_header,
	void **out_mem_base
) {
	// EXL, 31-Oct-2026: ASCII copy of the module path, its directory is the first
	//   search location for DT_NEEDED .so dependencies.
	char module_dir[DL_FS_MAX_URI_NAME_LENGTH + 1];
	PORTABLE_u_utoa(file_path, module_dir);
	char *dir_sep = (char *) PORTABLE_strchr(module_dir, '/');
	if (dir_sep != NULL) {
		*(dir_sep + 1) = ASCII_NULL;
	} else {
		module_dir[0] = ASCII_NULL;
	}

	// EXL, 31-Oct-2026: Per-image config "app.elf.cfg": optional fixed load_address
	//   (e.g. IRAM) + leave_it. Missing file = system allocator.
	EP3_Image_Cfg_T image_cfg;

	// TODO:
//	EP3_Image_Config_Load(file_path, &image_cfg);
	memset((void *) &image_cfg, 0, sizeof(EP3_Image_Cfg_T));

	// EXL, 31-Oct-2026: Two-pass dynamic linking, pass 1: deploy the image.
	EP3_DYN_Context dyn_ctx;
	if (EP3_ELF_DYN_Load(file_handle, elf_header, &image_cfg, &dyn_ctx) != RESULT_OK) {
		return RESULT_FAIL;
	}

	// EXL, 31-Oct-2026: Register the ELF as a symbol provider BEFORE the link pass, so
	//   the DT_NEEDED .so libraries can resolve the ELF exports during their relocation.
	//   Export addresses are valid right after deployment (relocations only fix
	//   intra-image pointers). The record also holds the DT_NEEDED refs for unload.
	EP3_SO *elf_provider = EP3_SO_Register_ELF(&dyn_ctx);

	// EXL, 31-Oct-2026: Pass 2: load DT_NEEDED dependencies, then relocate.
	EP3_ELF_DYN_Link(&dyn_ctx, module_dir);

	// EXL, 31-Oct-2026: The provider record keeps the loaded DT_NEEDED .so references
	//   so EP3_ELF_Unload can release them (a shared .so outlives one user).
	if (elf_provider != NULL) {
		EP3_SO_Attach_Needed(elf_provider, &dyn_ctx);
	}

	// EXL, 31-Oct-2026: Register the image BEFORE starting it, so the entry itself can
	//   see its own image in the registry (and the slot-full check trips before the run).
	//   A fixed load_address block is not owned by the loader: no FREE_MEM flag, the
	//   original block copy rides in the image record and is restored on unregister.
	EP3_Image *image = EP3_Image_Register(
		EP3_IMG_ELF, dyn_ctx.mem_base, dyn_ctx.mem_size, file_path, event,
		dyn_ctx.fixed_load ? 0 : EP3_IMG_FLAG_FREE_MEM
	);
	if (image == NULL) {
		// EXL, 31-Oct-2026: Unregistering the provider also releases the DT_NEEDED refs.
		EP3_SO_Unregister_ELF(dyn_ctx.mem_base);
		if (dyn_ctx.fixed_load) {
			// EXL, 31-Oct-2026: Restore the saved original block (no manager record yet).
			if (dyn_ctx.saved_copy != NULL) {
				UINT8 *save = (UINT8 *) dyn_ctx.saved_copy;
				UINT8 *orig = (UINT8 *) dyn_ctx.mem_base;
				for (UINT32 i = 0; i < dyn_ctx.mem_size; ++i) {
					orig[i] = save[i];
				}
				MEM_Free(dyn_ctx.saved_copy);
			}
		} else {
			MEM_Free(dyn_ctx.mem_base);
		}
		return RESULT_FAIL;
	}
	image->saved_copy = dyn_ctx.saved_copy;

	// EXL, 31-Oct-2026: Start ELF from the "e_entry" address, "start" stub which calls
	//   "Register" ELF entry point. The event is passed through to the "reserve" slot.
	// EXL, 02-Nov-2026: Event base assignment (em2 style): the ep3.cfg autorun code
	//   pins the base explicitly, otherwise the loader allocates a fresh 0x40 block.
	BOOL event_auto = (event == 0);
	if (event_auto) {
		event = EP3_API_Request_Event_Base();
	}

	// EXL, 02-Nov-2026: Build the EP3_ImageArgs_T block (path, argv/envp, event, dir,
	//   img_man + api dispatch tables). Owned by the image record, freed on unregister.
	EP3_ImageArgs_T *img_args = EP3_ImageArgs_Build(file_path, params, event);
	if (img_args == NULL) {
		L("[EP3 ELF]: %s\n", "Failed to build the image arguments.");
		if (event_auto) {
			EP3_API_Release_Event_Base(event);
		}
		EP3_SO_Unregister_ELF(dyn_ctx.mem_base);
		if (dyn_ctx.fixed_load) {
			if (dyn_ctx.saved_copy != NULL) {
				UINT8 *save = (UINT8 *) dyn_ctx.saved_copy;
				UINT8 *orig = (UINT8 *) dyn_ctx.mem_base;
				for (UINT32 i = 0; i < dyn_ctx.mem_size; ++i) {
					orig[i] = save[i];
				}
				MEM_Free(dyn_ctx.saved_copy);
			}
		} else {
			MEM_Free(dyn_ctx.mem_base);
		}
		return RESULT_FAIL;
	}
	image->args_block = img_args;

	// EXL, 02-Nov-2026: Start ELF from the "e_entry" address ("EP3_Main"). RESULT_OK
	//   keeps the image; any other result unloads it immediately (failed start).
	D("[EP3 ELF]: Starting ELF at 0x%08X\n", dyn_ctx.phys_base + elf_header->e_entry - dyn_ctx.virtual_base);

#if !defined(FTR_HOST_BUILD)
	UINT32 entry_result = ((EP3_Image_Entry_T) (dyn_ctx.phys_base + elf_header->e_entry - dyn_ctx.virtual_base))(img_args);
#else
	UINT32 entry_result = 0;
#endif
	D("[EP3 ELF]: %s\n", "ELF returned");

	*out_mem_base = dyn_ctx.mem_base;

	// EXL, 02-Nov-2026: A non-OK result means failed start: unload the image now and
	//   release the auto-assigned event base.
	if (entry_result != (UINT32) RESULT_OK) {
		L("[EP3 ELF]: Entry returned %d, unloading the image.\n", entry_result);
		*out_mem_base = NULL;
		if (event_auto) {
			EP3_API_Release_Event_Base(event);
		}
		EP3_ELF_Unload(dyn_ctx.mem_base);
		return RESULT_FAIL;
	}

	return RESULT_OK;
}

STATUS EP3_ELF_Load(const WCHAR *file_path, const char *params, UINT32 event, void **out_elf) {
	STATUS status = RESULT_FAIL;
	char elf_file_path[DL_FS_MAX_URI_NAME_LENGTH + 1];

	if ((file_path == NULL) || (file_path[0] == UNICODE_NULL)) {
		D("[EP3 ELF]: %s\n", "Argument file_path is NULL or empty.");
		return RESULT_FAIL;
	}
	if (out_elf != NULL) {
		*out_elf = NULL;
	}

	// EXL, 01-Nov-2026: Refuse to launch a second instance of an already running ELF.
	//   .so libraries do not need this: the dynamic linker dedups them by name (refs).
	if (EP3_Image_Find_By_Uri(file_path, EP3_IMG_ELF) != NULL) {
		char running_path[DL_FS_MAX_URI_NAME_LENGTH + 1];
		PORTABLE_u_utoa(file_path, running_path);
		L("[EP3 ELF]: '%s' is already running, launch refused.\n", running_path);
		return RESULT_FAIL;
	}

	DL_FS_SIZE_T file_size = DL_FsSGetFileSize(file_path, DL_FS_OWNER_RESERVED);
	if (file_size < FILE_SIZE_TOO_SMALL) {
		PORTABLE_u_utoa(file_path, elf_file_path);
		D("[EP3 ELF]: File '%s' is not exist or too small (%d bytes).\n", elf_file_path, file_size);
		return RESULT_FAIL;
	}

	DL_FS_HANDLE_T file_handle = DL_FsOpenFile(file_path, DL_FS_READ_MODE, DL_FS_OWNER_RESERVED);
	if (file_handle == DL_FS_HANDLE_INVALID) {
		PORTABLE_u_utoa(file_path, elf_file_path);
		D("[EP3 ELF]: Failed to open '%s' file.\n", elf_file_path);
		return RESULT_FAIL;
	}

	Elf32_Ehdr elf_header;
	status = EP3_ELF_Read_Header(file_handle, &elf_header);
	if (status != RESULT_OK) {
		DL_FsCloseFile(file_handle);
		return status;
	}

	status = EP3_ELF_Flavor(file_handle, &elf_header);
	if (status != RESULT_OK) {
		DL_FsCloseFile(file_handle);
		return status;
	}

	D("[EP3 ELF]: %s\n", "Loading ELF file.");
	D("%s\n", "ELF Header:");
	D("\te_type=0x%04X\n", elf_header.e_type);
	D("\te_entry=0x%08X\n", elf_header.e_entry);
	D("\te_phoff=0x%08X\n", elf_header.e_phoff);
	D("\te_phnum=0x%04X\n", elf_header.e_phnum);
	D("\te_shoff=0x%08X\n", elf_header.e_shoff);
	D("\te_shnum=0x%04X\n", elf_header.e_shnum);

	void *elf_mem_base = NULL;
	status = EP3_ELF_EP3_Load(file_handle, file_path, params, event, &elf_header, &elf_mem_base);

	DL_FsCloseFile(file_handle);

	if ((status == RESULT_OK) && (out_elf != NULL)) {
		*out_elf = elf_mem_base;
	}

	return status;
}

STATUS EP3_ELF_Unload(void *elf_ptr) {
	if (elf_ptr == NULL) {
		D("[EP3 ELF]: %s\n", "Argument elf_ptr is NULL.");
		return RESULT_FAIL;
	}

	EP3_Image *image = EP3_Image_Find(elf_ptr);
	if (image == NULL) {
		D("[EP3 ELF]: Unknown ELF pointer: 0x%08X\n", (UINTPTR) elf_ptr);
		return RESULT_FAIL;
	}

	D("[EP3 ELF]: Unloading ELF at 0x%08X (%d bytes).\n", (UINTPTR) image->mem_base, image->mem_size);

	// EXL, 31-Oct-2026: Drop the ELF symbol provider record and release the refcounts
	//   of its DT_NEEDED .so dependencies (a shared .so survives until the last user).
	EP3_SO_Unregister_ELF(elf_ptr);

	return EP3_Image_Unregister(image);
}

// EXL, 31-Oct-2026: The live DEF library context. Kept here so the hot reload can be
//   triggered at any time through the registered EP3_API_Def_Reload() call.
static DEF_LIB_SYM_T *EP3_Def_Library = NULL;
static UINT32 EP3_Def_Cnt = 0;
static UINT32 EP3_Def_Capacity = 0;
// static DEF_LIB_SYM_T *EP3_Def_Consts = NULL;      // C lines, separate namespace.
// static UINT32 EP3_Def_Const_Cnt = 0;

// EXL, 31-Oct-2026: Hot reload of the DEF library, callable from anywhere (registered
//   into the DEF library table itself). Merge semantics: new symbols inserted, address/
//   type fixes applied, removed symbols kept — see EP3_DEF_Library_Reload().
// void EP3_API_Def_Reload(void) {
// 	if (EP3_Def_Library == NULL) {
// 		L("[EP3 DEF]: %s\n", "Reload: the DEF library is not initialized yet.");
// 		return;
// 	}
//
// 	if (EP3_Def_Consts != NULL) {
// 		if (EP3_DEF_Library_Reload_All(
// 			EP3_Def_Library, &EP3_Def_Cnt,
// 			EP3_Def_Consts, &EP3_Def_Const_Cnt,
// 			EP3_Def_Capacity
// 		) != RESULT_OK) {
// 			EP3_DEF_Library_Reload(EP3_Def_Library, &EP3_Def_Cnt, EP3_Def_Capacity);
// 			EP3_Def_Const_Cnt = EP3_DEF_Library_Load_Consts(EP3_Def_Consts, EP3_Def_Capacity);
// 		}
// 		EP3_DEF_Library_Set_Consts(EP3_Def_Consts, EP3_Def_Const_Cnt);
// 	} else {
// 		EP3_DEF_Library_Reload(EP3_Def_Library, &EP3_Def_Cnt, EP3_Def_Capacity);
// 	}
// }

__attribute__((used, section(".text.ep3.elf_entry_point")))
void EP3_ELF_Loader_MainRegister(void) {
	L("%s\n", "Hello Moto!");

	// EXL, 31-Oct-2026: Parse ep3.cfg (settings + autorun) before anything else.
	EP3_Config_T config;
	// TODO:
//	if (EP3_Config_Load(&config) != RESULT_OK) {
//		L("[EP3 ELF]: %s\n", "Failed to load config, using defaults.");
//		EP3_Config_Defaults(&config);
//	}

	// EXL, 31-Oct-2026: Init the image registry with the configured slot count.
	EP3_Image_Init(config.max_elfs);

	EP3_Def_Library = (DEF_LIB_SYM_T *) MEM_Alloc(sizeof(DEF_LIB_SYM_T) * config.lib_capacity);
	if (EP3_Def_Library == NULL) {
		L("Cannot allocate bytes: %d\n", sizeof(DEF_LIB_SYM_T) * config.lib_capacity);
		return;
	}
	EP3_Def_Capacity = config.lib_capacity;

	// EXL, 02-Nov-2026: Load the constants namespace ("C" def lines) into its own
	//   table (same capacity as the function table) and expose it to the fixup API.
	// EP3_Def_Consts = (DEF_LIB_SYM_T *) MEM_Alloc(sizeof(DEF_LIB_SYM_T) * EP3_Def_Capacity);
	// if (EP3_Def_Consts != NULL) {
	// 	if (EP3_DEF_Library_Load_All(
	// 		EP3_Def_Library, EP3_Def_Consts, EP3_Def_Capacity,
	// 		&EP3_Def_Cnt, &EP3_Def_Const_Cnt
	// 	) != RESULT_OK) {
	// 		// Preserve the separate-load behavior if either table cannot be parsed.
	// 		EP3_Def_Cnt = EP3_DEF_Library_Load(EP3_Def_Library, EP3_Def_Capacity);
	// 		EP3_Def_Const_Cnt = EP3_DEF_Library_Load_Consts(EP3_Def_Consts, EP3_Def_Capacity);
	// 	}
	// 	EP3_DEF_Library_Set_Consts(EP3_Def_Consts, EP3_Def_Const_Cnt);
	// } else {
	// 	EP3_Def_Cnt = EP3_DEF_Library_Load(EP3_Def_Library, EP3_Def_Capacity);
	// }

	EP3_DEF_LIB_Reload();

	// EP3_DEF_Library_Insert(EP3_Def_Library, &EP3_Def_Cnt, FNV1A32("EP3_API_Viewer"), (UINTPTR) EP3_APP_View);
	L("[EP3 ELF]: Symbols: %d\n", EP3_Def_Cnt);

	// EXL, 31-Oct-2026: Init the .so subsystem: resolver context (DEF lib, by pointer so
	//   hot def reloads are picked up) + search paths.
	EP3_SO_Init(EP3_Def_Library, &EP3_Def_Cnt, config.libpaths, config.libpath_cnt);

	// EXL, 01-Nov-2026: Init the shared environment variables (all images see one table).
	EP3_Env_Init(config.env_max, config.env_name_max, config.env_value_max);

	// EXL, 31-Oct-2026: Expose the loader API to ELFs through the DEF library table, so
	//   they call dlopen/dlsym/dlclose/dlerror and the def hot reload like any other
	//   firmware function.
	EP3_DEF_Library_Insert(EP3_Def_Library, FNV1A32("EP3_API_Logger"), (UINTPTR) EP3_API_Logger);
	EP3_DEF_Library_Insert(EP3_Def_Library, FNV1A32("dlopen"), (UINTPTR) EP3_dlopen);
	EP3_DEF_Library_Insert(EP3_Def_Library, FNV1A32("dlsym"), (UINTPTR) EP3_dlsym);
	EP3_DEF_Library_Insert(EP3_Def_Library, FNV1A32("dlclose"), (UINTPTR) EP3_dlclose);
	EP3_DEF_Library_Insert(EP3_Def_Library, FNV1A32("dlerror"), (UINTPTR) EP3_dlerror);
	// EP3_DEF_Library_Insert(EP3_Def_Library, &EP3_Def_Cnt, FNV1A32("EP3_API_Def_Reload"), (UINTPTR) EP3_API_Def_Reload);

	// EXL, 01-Nov-2026: The config storage API is reachable from ELFs the same way.
	// EP3_DEF_Library_Insert(EP3_Def_Library, FNV1A32("EP3_API_CFG_TXT_SaveOption"), (UINTPTR) EP3_API_CFG_TXT_SaveOption);
	// EP3_DEF_Library_Insert(EP3_Def_Library, FNV1A32("EP3_API_CFG_TXT_ReadOption"), (UINTPTR) EP3_API_CFG_TXT_ReadOption);
	// EP3_DEF_Library_Insert(EP3_Def_Library, FNV1A32("EP3_API_CFG_BIN_Save"), (UINTPTR) EP3_API_CFG_BIN_Save);
	// EP3_DEF_Library_Insert(EP3_Def_Library, FNV1A32("EP3_API_CFG_BIN_Read"), (UINTPTR) EP3_API_CFG_BIN_Read);

	// EXL, 01-Nov-2026: The shared environment variables are reachable from images too.
	EP3_DEF_Library_Insert(EP3_Def_Library, FNV1A32("setenv"), (UINTPTR) EP3_API_setenv);
	EP3_DEF_Library_Insert(EP3_Def_Library, FNV1A32("getenv"), (UINTPTR) EP3_API_getenv);
	EP3_DEF_Library_Insert(EP3_Def_Library, FNV1A32("unsetenv"), (UINTPTR) EP3_API_unsetenv);
	EP3_DEF_Library_Insert(EP3_Def_Library, FNV1A32("EP3_API_Send_Event"), (UINTPTR) EP3_API_Send_Event);
	EP3_DEF_Library_Insert(EP3_Def_Library, FNV1A32("EP3_API_Send_Event_To_App"), (UINTPTR) EP3_API_Send_Event_To_App);
	EP3_DEF_Library_Insert(EP3_Def_Library, FNV1A32("EP3_API_Send_Event_To_App_Empty"), (UINTPTR) EP3_API_Send_Event_To_App_Empty);
	EP3_DEF_Library_Insert(EP3_Def_Library, FNV1A32("EP3_API_Request_Event_Base"), (UINTPTR) EP3_API_Request_Event_Base);
	// EP3_DEF_Library_Insert(EP3_Def_Library, &EP3_Def_Cnt, FNV1A32("EP3_API_Const_Fix_Table"), (UINTPTR) EP3_API_Const_Fix_Table);
	// EP3_DEF_Library_Insert(EP3_Def_Library, &EP3_Def_Cnt, FNV1A32("EP3_API_Const_Get"), (UINTPTR) EP3_API_Const_Get);
	EP3_DEF_Library_Insert(EP3_Def_Library, FNV1A32("EP3_API_Init_Event_Handlers_Tbl"), (UINTPTR) EP3_API_Init_Event_Handlers_Tbl);

	// EXL, 31-Oct-2026: Smoke test load kept from the previous iteration, runs only
	//   when there is no autorun list to execute.
//	if (config.autorun_cnt == 0) {
//		EP3_ELF_Load(L"h.elf", NULL, 0, NULL);
//	}

	// EXL, 31-Oct-2026: Run autorun entries in config file order. The event is passed
	//   through to the ELF entry ("reserve" slot). One failed entry does not stop the rest.
	for (UINT32 i = 0; i < config.autorun_cnt; ++i) {
		EP3_Autorun_Entry_T *entry = &config.autorun[i];

		WCHAR uri[EP3_CFG_MAX_PATH];
		PORTABLE_u_atou(entry->uri, uri);

		L("[EP3 ELF]: Autorun #%d: '%s' event=0x%08X\n", i, entry->uri, entry->event);

		if (EP3_ELF_Load(uri, entry->args[0] ? entry->args : NULL, entry->event, NULL) != RESULT_OK) {
			L("[EP3 ELF]: Autorun #%d failed, continuing.\n", i);
		}
	}

	L("%s\n", "End!");
}

STATUS EP3_API_View(const char *title, const char *format, ...) {
	// TODO:
	UNUSED(title);
	UNUSED(format);

	return RESULT_OK;
}
