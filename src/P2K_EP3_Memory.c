#include <P2K_SDK_Base.h>
#include <P2K_SUAPI.h>
#include <P2K_UIS_Memory.h>
#include <P2K_J2ME_System.h>

#include <P2K_Logger.h>

#include <P2K_EP3_Memory.h>

EP3_EXTERNAL void *MEM_Alloc(const UINT32 size) {
#if defined(FTR_ALLOC_SUAPI)
	SU_RET_STATUS status;
	void *address = suAllocMem(size, &status);
	if (status != SU_OK) {
		L("[EP3 MEM E]: %s\n", "Cannot allocate memory");
		L("[EP3 MEM E]: %s\n", "suAllocMem()");
		L("[EP3 MEM E]:  status=%d\n", status);
		L("[EP3 MEM E]:  size=%d\n", size);
		return NULL;
	}
	return address;
#elif defined(FTR_ALLOC_UIS)
	UIS_ALLOCATION_ERROR_T status;
	void *address = uisAllocateMemory(size, &status);
	if (status != UIS_MEMORY_ALLOCATION_SUCCESS) {
		L("[EP3 MEM E]: %s\n", "Cannot allocate memory");
		L("[EP3 MEM E]: %s\n", "uisAllocateMemory()");
		L("[EP3 MEM E]:  status=%d\n", status);
		L("[EP3 MEM E]:  size=%d\n", size);
		return NULL;
	}
	return address;
#elif defined(FTR_ALLOC_J2ME)
	void *address = AmMemAllocPointer((INT32) size);
	if (address == NULL) {
		L("[EP3 MEM E]: %s\n", "Cannot allocate memory");
		L("[EP3 MEM E]: %s\n", "AmMemAllocPointer()");
		L("[EP3 MEM E]:  size=%d\n", size);
	}
	return address;
#else
	#error "Set FTR_ALLOC_SUAPI or FTR_ALLOC_UIS or FTR_ALLOC_J2ME defines!"
#endif /* FTR_ALLOC_SUAPI, FTR_ALLOC_UIS, FTR_ALLOC_J2ME */
}

EP3_EXTERNAL void MEM_Free(void *address) {
#if defined(FTR_ALLOC_SUAPI)
	suFreeMem(address);
#elif defined(FTR_ALLOC_UIS)
	uisFreeMemory(address);
#elif defined(FTR_ALLOC_J2ME)
	AmMemFreePointer(address);
#else
	#error "Set FTR_ALLOC_SUAPI or FTR_ALLOC_UIS or FTR_ALLOC_J2ME defines!"
#endif /* FTR_ALLOC_SUAPI, FTR_ALLOC_UIS, FTR_ALLOC_J2ME */
}

EP3_EXTERNAL void *MEM_Clone(const void *src_addr, SIZE_T size) {
	P();

	if (src_addr == NULL) {
		return NULL;
	}
	if (size < MEM_MEMORY_SIZE_TOO_SMALL) {
		return NULL;
	}

	void *dst_addr = MEM_Alloc(size);
	if (dst_addr == NULL) {
		return NULL;
	}

	D("[EP3 BIN I]: %s\n", "Cloning memory...");
	D("[EP3 BIN I]: dst_addr=0x%08X\n", dst_addr);
	D("[EP3 BIN I]: src_addr=0x%08X\n", src_addr);
	D("[EP3 BIN I]: size=%d\n", size);
	memcpy(dst_addr, src_addr, size);

	return dst_addr;
}

EP3_EXTERNAL void *MEM_Restore(void *dst_addr, void *src_addr, SIZE_T size) {
	P();

	if (dst_addr == NULL) {
		return NULL;
	}
	if (src_addr == NULL_ADDR) {
		return NULL;
	}
	if (size <= MEM_MEMORY_SIZE_TOO_SMALL) {
		return NULL_ADDR;
	}

	D("[EP3 BIN I]: %s\n", "Restoring memory...");
	D("[EP3 BIN I]: dst_addr=0x%08X\n", dst_addr);
	D("[EP3 BIN I]: src_addr=0x%08X\n", src_addr);
	D("[EP3 BIN I]: size=%d\n", size);

	memcpy(dst_addr, src_addr, size);

	MEM_Free(src_addr);

	return dst_addr;
}
