#include <P2K_SDK_Base.h>

#include <P2K_Logger.h>

#include <P2K_EP3_Base.h>
#include <P2K_EP3_Memory.h>
#include <P2K_EP3_File_System.h>
#include <P2K_EP3_CFG_Config.h>
#include <P2K_EP3_BIN_Loader.h>

EP3_INTERNAL EP3_STATUS_T BIN_LDR_Jump_To(LOAD_ARGS_T *args) {
	/*
	 * EXL, 15-Nov-2026:
	 *
	 * Сделаем адрес загрузки нечётным, если это нужно. Это позволит
	 * переключить режим процессора из ARM в Thumb. В случае использования
	 * ARM вместо Thumb или M-CORE этот бит выставлять не имеет смысла.
	 */
	const ADDR jump_addr = (args->bit_addr) ? (args->load_addr | ((ADDR) 1)) : args->load_addr;

	LU("[EP3 BIN I]: => Run: %s\n", args->fpath);
	L("[EP3 BIN I]:  jump_addr=" PRI_ADDR "\n", (ADDR) jump_addr);

#if !defined(FTR_HOST_BUILD)
	// TODO: Check twice cast there.
	const EP3_BIN_LOADER_FUNC_T jump_func = (const EP3_BIN_LOADER_FUNC_T) jump_addr;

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
	const EP3_STATUS_T jump_ret = STATUS_BIN_OK;
#endif /* !FTR_HOST_BUILD */

	L("[EP3 BIN I]:  jump_ret=0x%08X\n", (UINT32) jump_ret);
	return jump_ret;
}

EP3_PUBLIC_API EP3_STATUS_T EP3_API_BIN_Jump(LOAD_ARGS_T *args) {
	P();

	if (IS_NULL(args)) {
		P();
		return STATUS_BIN_FAIL_ARGS_NULL;
	}

	args->max_size = 0x1000000; /* 16 MiB */
	EP3_STATUS_T ret_status = FS_Load_Binary_File(args);
	if (ret_status != STATUS_FST_OK) {
		L("[EP3 BIN E]: (FS_Load_Binary_File) ret=0x%08X\n", (UINT32) ret_status);
		return STATUS_BIN_FAIL_LOAD_FILE;
	}

	/*
	 * EXL, 15-Nov-2026:
	 *
	 * Прыгаем на адрес для исполнения загруженного кода, проверять код его возврата не нужно.
	 *
	 * Внимание, освобождение выделенной памяти при отсутствии
	 * флага `load_addr_alloc` при котором будет аллоцирование памяти
	 * и будет выдан случайный адрес в RAM, так же как и освобождение
	 * и возврат клонированной памяти по флагу `save_addr_alloc` на место
	 * должно производиться внутри самого приложения, поскольку если это
	 * приложение запущено в рамках P2K/Synergy/AFW фреймворков, его
	 * исполнение нелинейно и событийно.
	 *
	 * Проверка на уже запущенный на телефоне код тоже должна выполняться
	 * на стороне приложения через регистрацию имён в SUAPI или токен
	 * приложения AFW.
	 */

	ret_status = BIN_LDR_Jump_To(args);
	UNUSED(ret_status);

	return STATUS_BIN_OK;
}

EP3_PUBLIC_API EP3_STATUS_T EP3_API_BIN_Load(LOAD_ARGS_T *args) {
	P();

	if (IS_NULL(args)) {
		P();
		return STATUS_BIN_FAIL_ARGS_NULL;
	}

	/*
	 * EXL, 15-Nov-2026:
	 *
	 * Сохраняем локальные копии значений аргументов, так как
	 * далее они могут быть переопределены конфигурационным файлом.
	 */
	CFG_EXE_T cfg;
	if (CFG_Executable_Load(&cfg, args->fpath) == STATUS_CFG_OK) {
		P();
		args->load_addr = cfg.addr_load;
		args->bit_addr = cfg.addr_bit;
		args->load_mode = (cfg.addr_save) ? LOAD_MODE_CLONE : LOAD_MODE_NONE;
	}

	args->max_size = 0x1000000; /* 16 MiB */

	/*
	 * EXL, 15-Nov-2026:
	 *
	 * Ранее официальный компилятор M-CORE GCC не умел генерировать
	 * позиционно-независимый код с помощью флагов `-fPIC`, `-fPIE` и `-pie`,
	 * поэтому мы не могли использовать случайный адрес в памяти, который
	 * выдавал нам аллокатор и были вынуждены использовать фиксированный адрес
	 * в памяти для загрузки программы. К счастью, в новом форке компилятора
	 * M-CORE GCC появилась возможность генерации позиционно-независимого кода.
	 */
	EP3_STATUS_T ret_status = FS_Load_Binary_File(args);
	if (ret_status != STATUS_FST_OK) {
		L("[EP3 BIN E]: (FS_Load_Binary_File) ret=0x%08X\n", (UINT32) ret_status);
		return STATUS_BIN_FAIL_LOAD_FILE;
	}

	if (args->register_it) {
		L("[EP3 BIN W]: %s\n", "Not yet implemented!");
		// D("[EP3 BIN D]: %s\n", "Will register binary!");
		// TODO: Not yet implemented.
	}

	ret_status = BIN_LDR_Jump_To(args);
	if (ret_status == STATUS_BIN_FREE_MEMORY) {
		EP3_API_BIN_Free(args);
	}

	return STATUS_BIN_OK;
}

EP3_PUBLIC_API EP3_STATUS_T EP3_API_BIN_Free(LOAD_ARGS_T *args) {
	P();

	if (IS_NULL(args)) {
		P();
		return STATUS_BIN_FAIL_ARGS_NULL;
	}

	if (args->register_it) {
		L("[EP3 BIN W]: %s\n", "Not yet implemented!");
		// D("[EP3 BIN D]: %s\n", "Will unregister binary!");
		// TODO: Not yet implemented.
	}
	if (args->load_mode == LOAD_MODE_ALLOC) {
		D("[EP3 BIN D]: %s\n", "Freed memory!");
		D("[EP3 BIN D]:  load_addr=" PRI_ADDR "\n", (ADDR) args->load_addr);
		MEM_Free((void *) args->load_addr);
	}
	if (args->load_mode == LOAD_MODE_CLONE) {
		D("[EP3 BIN D]: %s\n", "Restore memory!");
		D("[EP3 BIN D]:  load_addr=" PRI_ADDR "\n", (ADDR) args->load_addr);
		D("[EP3 BIN D]:  save_addr=" PRI_ADDR "\n", (ADDR) args->save_addr);
		MEM_Restore((void *) args->load_addr, (void *) args->save_addr, args->load_size);
	}

	return STATUS_BIN_OK;
}
