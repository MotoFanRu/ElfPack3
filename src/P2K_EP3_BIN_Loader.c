#include <P2K_SDK_Base.h>

#include <P2K_Logger.h>

#include <P2K_EP3_Base.h>
#include <P2K_EP3_Args.h>
#include <P2K_EP3_File_System.h>
#include <P2K_EP3_CFG_Config.h>
#include <P2K_EP3_Exec_Manager.h>
#include <P2K_EP3_Events.h>
#include <P2K_EP3_BIN_Loader.h>

EP3_INTERNAL EP3_STATUS_T BIN_LDR_Jump_To(EXEC_ARGS_T *args) {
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

	LU("[EP3 BIN I]: => Run: %s\n", args->largs.fpath);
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
	const EP3_STATUS_T jump_ret = STATUS_EP3_OK;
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

	if (IS_ZERO(args->ev_base) || (args->ev_base == AFW_EV_NULL)) {
		args->ev_base = EVT_Request_Base();
	}

	args->min_size = FS_FILE_SIZE_TOO_SMALL;
	args->max_size = FS_FILE_SIZE_TOO_LARGE;
	EP3_STATUS_T ret_status = FS_Load_Binary_File(args);
	if (ret_status != STATUS_FST_OK) {
		L("[EP3 BIN E]: (FS_Load_Binary_File) ret=0x%08X\n", (UINT32) ret_status);
		return ret_status;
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

	EXEC_ARGS_T exec_args = { 0 };
	exec_args.largs = *args;
	ret_status = BIN_LDR_Jump_To(&exec_args);
	UNUSED(ret_status);

	return STATUS_BIN_OK;
}

EP3_PUBLIC_API EP3_STATUS_T EP3_API_BIN_Load(LOAD_ARGS_T *args) {
	P();

	if (IS_NULL(args)) {
		P();
		return STATUS_BIN_FAIL_ARGS_NULL;
	}

	if (IS_ZERO(args->ev_base) || (args->ev_base == AFW_EV_NULL)) {
		args->ev_base = EVT_Request_Base();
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
		args->ev_base = cfg.ev_base;
		args->load_mode = (cfg.addr_save) ? LOAD_MODE_CLONE : LOAD_MODE_NONE;
	}

	args->min_size = FS_FILE_SIZE_TOO_SMALL;
	args->max_size = FS_FILE_SIZE_TOO_LARGE;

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
		return ret_status;
	}

	EXEC_ARGS_T exec_args = { 0 };
	exec_args.largs = *args;
	EXEC_ARGS_T *p_exec_args = &exec_args;

	if (args->register_it) {
		ret_status = ECM_Exec_Register(&exec_args);
		if (ret_status != STATUS_ECM_OK) {
			L("[EP3 BIN E]: (ECM_Exec_Register) ret=0x%08X\n", (UINT32) ret_status);
			FS_Load_Free(args);
			return ret_status;
		}
		ret_status = ECM_Exec_Find(&p_exec_args, args->fpath);
		if (ret_status != STATUS_ECM_OK) {
			L("[EP3 BIN E]: (ECM_Exec_Find) ret=0x%08X\n", (UINT32) ret_status);
			ECM_Exec_Unregister(args->fpath);
			return ret_status;
		}
	}

	ret_status = BIN_LDR_Jump_To(p_exec_args);
	if (ret_status != STATUS_EP3_OK) {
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

	EP3_STATUS_T ret_status;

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
			L("[EP3 BIN E]: (ECM_Exec_Deregister) ret=0x%08X\n", (UINT32) ret_status);
			return ret_status;
		}
	}

	return STATUS_BIN_OK;
}
