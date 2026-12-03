#include <P2K_SDK_Base.h>

#include <P2K_Logger.h>

#include <P2K_EP3_Base.h>
#include <P2K_EP3_File_System.h>
#include <P2K_EP3_CFG_Common.h>
#include <P2K_EP3_Memory.h>
#include <P2K_EP3_BIN_Loader.h>

EP3_PUBLIC_API EP3_STATUS_T EP3_API_BIN_Jump(BIN_ARGS_T *args) {
	P();

	if (
		FS_Read_Binary_File(
			args->load_addr,
			args->file_addr,
			args->save_addr,
			&args->load_size,
			&args->file_size,
			args->fpath,
			args->load_addr_alloc,
			args->save_addr_alloc
		) != STATUS_FS_OK
	) {
		P();
		return STATUS_BIN_FAIL_FILE;
	}

	/*
	 * EXL, 15-Nov-2026:
	 *
	 * Сделаем адрес загрузки нечётным, если это нужно. Это позволит
	 * переключить режим процессора из ARM в Thumb. В случае использования
	 * ARM вместо Thumb или M-CORE этот бит выставлять не имеет смысла.
	 */
	if (args->set_addr_bit) {
		args->file_addr = (ADDR *) (((ADDR) args->file_addr) | 1);
	}

	/*
	 * EXL, 15-Nov-2026:
	 *
	 * Прыгаем на адрес для исполнения загруженного кода и затем проверяем
	 * код его возврата.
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
	LU("[E3 BL I]: Will run: %s\n", args->fpath);
	L("[E3 BL I]: Jump to file_addr=" PRI_ADDR "\n", (ADDR) args->file_addr);
	const EP3_BIN_LOADER_ROUTINE_T jump_to = (EP3_BIN_LOADER_ROUTINE_T) ((ADDR) args->file_addr);
	const STATUS jump_status = jump_to(args);
	L("[E3 BL I]: jump_status=0x%08X\n", jump_status);

	return STATUS_BIN_OK;
}

EP3_PUBLIC_API EP3_STATUS_T EP3_API_BIN_Load(BIN_ARGS_T *args) {
	P();

	/*
	 * EXL, 15-Nov-2026:
	 *
	 * Сохраняем локальные копии значений аргументов, так как
	 * далее они могут быть переопределены конфигурационным файлом.
	 */
	CFG_EXE_T cfg;
	if (CFG_Executable_Load(&cfg, args->fpath) == STATUS_CFG_OK) {
		P();
		args->load_addr = (ADDR *) cfg.load_addr;
		args->save_addr_alloc = !(cfg.leave_it);
	}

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
	if (
		FS_Read_Binary_File(
			args->load_addr,
			args->file_addr,
			args->save_addr,
			&args->load_size,
			&args->file_size,
			args->fpath,
			args->load_addr_alloc,
			args->save_addr_alloc
		) != STATUS_FS_OK
	) {
		P();
		return STATUS_BIN_FAIL_FILE;
	}

	if (args->set_addr_bit) {
		args->file_addr = (ADDR *) (((ADDR) args->file_addr) | 1);
	}

	if (args->register_binary) {
		D("[E3 BL D]: %s\n", "Will register binary!");
		// TODO: Not yet implemented.
	}

	LU("[E3 BL I]: Will run: %s\n", args->fpath);
	L("[E3 BL I]: Jump to file_addr=" PRI_ADDR "\n", (ADDR) args->file_addr);
	const EP3_BIN_LOADER_ROUTINE_T jump_to = (EP3_BIN_LOADER_ROUTINE_T) ((ADDR) args->file_addr);
	const STATUS jump_status = jump_to(args);
	L("[E3 BL I]: jump_status=0x%08X\n", jump_status);

	if (jump_status == STATUS_BIN_FREE_MEMORY) {
		EP3_API_BIN_Unload(args);
	}

	return STATUS_BIN_OK;
}

EP3_PUBLIC_API EP3_STATUS_T EP3_API_BIN_Unload(BIN_ARGS_T *args) {
	P();

	if (args->load_addr_alloc && args->load_addr) {
		P();
		return STATUS_BIN_FAIL_ARGS_WRONG;
	}

	if (args->register_binary) {
		D("[E3 BL D]: %s\n", "Will unregister binary!");
		// TODO: Not yet implemented.
	}
	if (args->load_addr_alloc) {
		D("[E3 BL D]: %s\n", "Will freed memory!");
		D("[E3 BL D]: args->load_addr=" PRI_ADDR "\n", (ADDR) args->load_addr);
		MEM_Free((void *) args->load_addr);
		args->load_addr = NULL;
	}
	if (args->save_addr_alloc) {
		D("[E3 BL D]: %s\n", "Will restore memory!");
		D("[E3 BL D]: args->load_addr=" PRI_ADDR "\n", (ADDR) args->load_addr);
		D("[E3 BL D]: args->save_addr=" PRI_ADDR "\n", (ADDR) args->save_addr);
		MEM_Restore((void *) args->load_addr, (void *) args->save_addr, args->load_size);
		args->save_addr = NULL;
	}

	return STATUS_BIN_OK;
}
