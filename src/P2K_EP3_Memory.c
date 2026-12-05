#include <P2K_SDK_Base.h>
#include <P2K_SUAPI.h>
#include <P2K_UIS_Memory.h>
#include <P2K_J2ME_System.h>

#include <P2K_Logger.h>

#include <P2K_EP3_Memory.h>

EP3_EXTERNAL void *MEM_Alloc(const UINT32 size) {
	P();
	D("[E3 MM D]: %s\n", "Alloc!");
	D("[E3 MM D]:  size=%d\n", size);
#if defined(FTR_ALLOC_SUAPI)
	SU_RET_STATUS status;
	void *address = suAllocMem(size, &status);
	if (status != SU_OK) {
		P();
		D("[E3 MM E]: %s\n", "Cant allocate on suAllocMem()!");
		D("[E3 MM E]:  size=%d\n", size);
		D("[E3 MM E]:  ret=0x%08X\n", status);
		return NULL;
	}
	return address;
#elif defined(FTR_ALLOC_UIS)
	UIS_ALLOCATION_ERROR_T status;
	void *address = uisAllocateMemory(size, &status);
	if (status != UIS_MEMORY_ALLOCATION_SUCCESS) {
		P();
		D("[E3 MM E]: %s\n", "Cant allocate on uisAllocateMemory()!");
		D("[E3 MM E]:  size=%d\n", size);
		D("[E3 MM E]:  ret=0x%08X\n", status);
		return NULL;
	}
	return address;
#elif defined(FTR_ALLOC_J2ME)
	void *address = AmMemAllocPointer((INT32) size);
	if (IS_NULL(address)) {
		P();
		D("[E3 MM E]: %s\n", "Cant allocate on AmMemAllocPointer()!");
		D("[E3 MM E]:  size=%d\n", size);
	}
	return address;
#else
	#error "Set FTR_ALLOC_SUAPI or FTR_ALLOC_UIS or FTR_ALLOC_J2ME defines!"
#endif /* FTR_ALLOC_SUAPI, FTR_ALLOC_UIS, FTR_ALLOC_J2ME */
}

EP3_EXTERNAL void *MEM_Free(void *addr) {
	P();
	D("[E3 MM D]: %s\n", "Freed!");
	D("[E3 MM D]:  addr=" PRI_ADDR "\n", (ADDR) addr);
#if defined(FTR_ALLOC_SUAPI)
	suFreeMem(addr);
#elif defined(FTR_ALLOC_UIS)
	uisFreeMemory(addr);
#elif defined(FTR_ALLOC_J2ME)
	AmMemFreePointer(addr);
#else
	#error "Set FTR_ALLOC_SUAPI or FTR_ALLOC_UIS or FTR_ALLOC_J2ME defines!"
#endif /* FTR_ALLOC_SUAPI, FTR_ALLOC_UIS, FTR_ALLOC_J2ME */
	return NULL;
}

EP3_EXTERNAL void *MEM_Clone(const void *src_addr, const SIZE_T size) {
	P();

	if (IS_NULL(src_addr)) {
		return NULL;
	}
	if (size <= MEM_MEMORY_SIZE_TOO_SMALL) {
		return NULL;
	}

	void *dst_addr = MEM_Alloc(size);
	if (IS_NULL(dst_addr)) {
		return NULL;
	}

	D("[E3 MM D]: %s\n", "Cloning memory...");
	D("[E3 MM D]: dst_addr=0x%08X\n", dst_addr);
	D("[E3 MM D]: src_addr=0x%08X\n", src_addr);
	D("[E3 MM D]: size=%d\n", size);
	memcpy(dst_addr, src_addr, size);

	return dst_addr;
}

EP3_EXTERNAL void *MEM_Restore(void *dst_addr, void *src_addr, const SIZE_T size) {
	P();

	if (IS_NULL(dst_addr) || IS_NULL(src_addr)) {
		return NULL;
	}
	if (size <= MEM_MEMORY_SIZE_TOO_SMALL) {
		return NULL;
	}

	D("[EP3 BIN I]: %s\n", "Restoring memory...");
	D("[EP3 BIN I]: dst_addr=0x%08X\n", dst_addr);
	D("[EP3 BIN I]: src_addr=0x%08X\n", src_addr);
	D("[EP3 BIN I]: size=%d\n", size);

	memcpy(dst_addr, src_addr, size);

	MEM_Free(src_addr);

	return dst_addr;
}
