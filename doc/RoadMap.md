# P2K-SDK-ELF / EP3 RoadMap

## Legend

* ✅ — Done
* 🟩 — Planned
* 🟨 — In Progress
* 🟥 — Failed
* 🟦 — Out of interest

## Dec, 2026

* ✅ Research alignment in used memory allocators.
* 🟨 Is SO Libraries really shared?
* 🟨 Reimplement BIN API.
* 🟨 Reimplement CFG API.
* 🟨 Reimplement DEF API.
* 🟨 Use .a libraries for both BIN and ELF parts.
* 🟨 Test rewritten Viewer, not sure if it works now.
* 🟨 Check Logs in API, I think should be L there instead of D.
* 🟨 API structure with API functions P2K_EP3_API_Functions.c?
* 🟨 sizeof(*pointer) instead of sizeof(BASE_TYPE_T)
* 🟨 Memory stat for ELF Loader structs!
* 🟨 Create 16, 32, 64 LP, 64 LLP headers?
* 🟨 Force 32-bit builds only.
* 🟨 Drop ELF_LDR_MAX_DT_NEEDED.

## Nov, 2026

* ✅ Environment variables.
* ✅ Entry point research.
* 🟨 Cache ARM invalidation research.
    (Note: Remember to ensure instruction/data cache coherence—e.g., flushing D-cache and invalidating I-cache—before jumping to jump_addr on your ARM926EJF-S and ARM1136JF-S targets, which have separate Harvard I/D caches!)
    Would you like to check cache invalidation/flushing for ARM926EJF-S / ARM1136JF-S before jump_func(args), or test the full EP3_API_BIN_Load -> EP3_API_BIN_Unload flow?
* ✅ Fix PLT patch.
* ✅ Test V() on Agent startup.
* ✅ Test ep3.log functional.
* 🟨 ROM, RAM, IROM, IRAM, and other benchmarks.

## Aug, 2026

* 🟨 Log refactoring.
* 🟨 Error code support.
* 🟨 ELF Loader integration.
* 🟨 Create Phoenix_Lab project.
* 🟨 Merge Phoenix_Lab project.

## Apr, 2026

* 🟨 SDK Migration.

  * ✅ Use typedefs for functions instead of `void *` everywhere.
  * 🟨 Check EXPORT_LIB, GET_DATA, GET_DATA_ADDR, GET_FUNC_ADDR macros.

* 🟨 Aleph Library.

  * ✅ Use OOP, slight refactoring.
  * ✅ None Type Problem.
  * 🟨 Drop SO lib rudiments?
  * 🟨 Patcher functionality.
  * 🟨 Patterns functionality.

* 🟨 Rework and research EP3 Logging system.

  * 🟨 Check va_args and logging functions.
  * ✅ Research vsprintf, visprintf, vsnprintf functions.
  * ✅ NULL Logger.
  * ✅ JAL Logger.
  * ✅ SUAPI Logger.
  * ✅ File Logger.
  * 🟦 Some Old Loggers like E380_Logger, KOSI_Logger, etc?

* 🟨 General "ElfLoaderStrap" patch + binary.

  * ✅ Research EM1 and EM2 ElfLoaderStrap.
  * ✅ Collect a general compiler flags.
  * 🟨 Research '0' pushing determining.
  * 🟨 Research allocator system.
  * ✅ Create a Minimal SDK + compiler subset.
  * ✅ Research `-fPIE` and `-pie` flags.
  * ✅ BootStrap + ElfStrap to fixed addresses.
  * ✅ Find at least 16 KB in RAM for ElfStrap.

* 🟨 Strap Applications research.

  * ✅ EP1
  * ✅ EG1
  * ✅ EP2
  * ✅ EM1
  * ✅ EM2
  * 🟨 Other?
  * 🟨 Should we use bare-metal ElfLoader impl. instead of Synergy Application?

* 🟨 Work on compilers & toolchains.

  * 🟩 Modern GCC 15+ for ARM
  * 🟩 Modern GCC 15+ for M-CORE
  * 🟩 Support libraries like libgcc for all supported archs.

    * 🟩 m210 big
    * 🟩 m340 big
    * 🟩 arm7 big
    * 🟩 arm9 big
    * 🟩 arm11 big
    * 🟩 arm7 little
    * 🟩 arm9 little
    * 🟩 arm11 little

  * 🟩 Add M-CORE and ARM? GCC cross-compiler building recipes itself for PC.

* 🟨 ELF Loaders in-depth research.

  * 🟨 Motorola EP1.
  * 🟨 Motorola EG1.
  * 🟨 Motorola EP2.
  * 🟨 Motorola EM1.
  * 🟨 Motorola EM2.
  * 🟨 Siemens EP3.
  * 🟨 SE farid1991/justdanpo.
  * 🟨 Sony J70 NiMar/Andrey Z.
  * 🟨 Other ElfLoaders from GitHub and AI.

## Mar, 2026

* ✅ Log Viewer App research.

  * ✅ Prepare all headers for Synergy (AFW + APP + UIS) App Skeleton.
  * ✅ Implement and check it.

* ✅ Tasks SUAPI research.

  * ✅ Inside firmwares.
  * ✅ Inside TFPG patch by Andy51.
  * ✅ Add second task.
  * ✅ Tasks support implemented.

* ✅ Python CLI tool skeleton.

  * ✅ Port migration tools to Aleph library.

* ✅ Create `build.py` and `config.py` scripts.

  * ✅ A minimal working skeleton of building and config scripts.

* ✅ Symbol definitions.

  * ✅ Specification document.
  * ✅ Convert tool.
  * ✅ Validator & parser.
  * ✅ Assembler generator with veneers.
  * ✅ Compiler support.

* ✅ Linker LDS script/templates for general SoCs.

  * ✅ Wally
  * ✅ Patriot
  * ✅ Rainbow
  * ✅ Rainbow PoG
  * ✅ Neptune LT/LCA
  * ✅ Neptune ULS
  * ✅ Neptune LTS
  * ✅ Neptune LTE
  * ✅ Neptune LTE2
  * ✅ Neptune LTE2 ROM4
  * ✅ Argon+
  * ✅ ArgonLV

* ✅ Setting developer environments.

  * ✅ C330-like.
  * ✅ A830-like.
  * ✅ E398/E1-like.

## Feb, 2026

* ✅ All-in-One ent. file from ARM/M-CORE libraries.

  * ✅ Create a tool which merge all symbols to one file for diffing.
  * ✅ Create all symbols sets.

* ✅ All-in-One ent. file from SDK headers.

  * ✅ Create a migration report file.
  * 🟦 Create a tool which merge all SDK entities to one file for diffing.
  * ✅ Prepare a different SDK sources for comparing entities and their mutable and immutable (gold) versions.

    * ✅ EP1 General.
    * ✅ EM1 General.
    * ✅ EP2 General.
    * ✅ EM2 General.
    * ✅ P2K-ELF-SDK Intermediate.
    * ✅ Andy51 SDK.
    * ✅ om2804 SDK.
    * ✅ G-Xad SDK.
    * ✅ Cool-T SDK.
    * ✅ E1 Leak.
    * ✅ E1000 Leak.
    * ✅ V9 Leak.

* ✅ Basic SDK skeleton (typedefs, core header files).

  * ✅ Motorola type definitions.
  * ✅ STD C/C++ type definitions.
  * ✅ Rust type definitions.
  * ✅ Primitives like bool, RESULT_OK, etc.
  * ✅ Feature file and List of Features.

* ✅ EP1/EP2/EP3 ELF format differences.
* ✅ Prepare FWs and environment for further developing.

  * ✅ E1, R373_49R, +MOOSE, NoRSA, E398_R373 Patch.
  * ✅ V3i, R4441D_03R, +MOOSE, NoRSA, PDS SecVer Patch.
  * ✅ V3x, R252211LD_E6P, NoRSA.
