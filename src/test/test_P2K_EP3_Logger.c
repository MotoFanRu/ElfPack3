#include <P2K_SDK_Base.h>

#include <P2K_Logger.h>

#include <P2K_EP3_Test.h>

#include <P2K_EP3_Base.h>
#include <P2K_EP3_Logger.h>

EP3_INTERNAL void test_EP3_API_LGR_Log(void) {
	EP3_API_LGR_Log(NULL);

	EP3_API_LGR_Log("");

	EP3_API_LGR_Log(" ");
	EP3_API_LGR_Log("\n");
	EP3_API_LGR_Log("Test\n");

	EP3_API_LGR_Log("Test %s\n", "Arg");
	EP3_API_LGR_Log("Test %d\n", 12345);
	EP3_API_LGR_Log("Test %i\n", 12345);
	EP3_API_LGR_Log("Test %u\n", 12345UL);
	EP3_API_LGR_Log("Test %lld\n", 1234567891923456684LL);
	EP3_API_LGR_Log("Test %llu\n", 12345678919234566847ULL);
	EP3_API_LGR_Log("Test %c\n", 'c');
	EP3_API_LGR_Log("Test %p\n", (void *) 0xDEADBEEF);

	EP3_API_LGR_Log("Test 0x%02X\n", 0x12);
	EP3_API_LGR_Log("Test 0x%04X\n", 0x1234);
	EP3_API_LGR_Log("Test 0x%08X\n", 0x12345678);
	EP3_API_LGR_Log("Test 0x%016llX\n", 0x0123456789ABCDEFULL);

	EP3_API_LGR_Log("Test %s %s\n", "Two", "Args");
	EP3_API_LGR_Log("Test %s %s %d\n", "Three", "Args", 12345);
	EP3_API_LGR_Log("Test %s %s %llu\n", "Three", "Args", 12345678919234566847ULL);
	EP3_API_LGR_Log("Test %s %s 0x%016llX\n", "Three", "Args", 0x0123456789ABCDEFULL);

	EP3_API_LGR_Log("Test " PRI_ADDR "\n", (ADDR) ((void *) 0xDEADBEEF));

	EP3_API_LGR_Log(
		"Test %s %s\n",
		"Two",
		"Long_Long_Long_Long_Long_Long_Long_Long_Long_Long_"
		"Long_Long_Long_Long_Long_Long_Long_Long_Long_Long_"
		"Long_Long_Long_Long_Long_Long_Long_Long_Long_Long_"
	);
	EP3_API_LGR_Log("\n");
}

EP3_INTERNAL void test_EP3_API_LGR_Unicode(void) {
	EP3_API_LGR_Unicode("U Null %s\n", NULL);
	EP3_API_LGR_Unicode("U Empty %s\n", L"");
	EP3_API_LGR_Unicode("U Space %s\n", L" ");

	EP3_API_LGR_Unicode("Test %s\n", L"Unicode");

	EP3_API_LGR_Unicode(
		"Test %s\n",
		L"Unicode_Unicode_Unicode_Unicode_Unicode_Unicode_"
		L"Unicode_Unicode_Unicode_Unicode_Unicode_Unicode_"
		L"Unicode_Unicode_Unicode_Unicode_Unicode_Unicode_"
	);
	EP3_API_LGR_Unicode("%s", L"\n");
}

EP3_INTERNAL void test_EP3_API_LGR_Log_Macros(void) {
	D(NULL);
	D("");
	D(" ");
	D("\n");
	D("Test\n");
	D("Test %s\n", "Arg");
	D("Test %d\n", 12345);
	D("Test %i\n", 12345);
	D("Test %u\n", 12345UL);
	D("Test %lld\n", 1234567891923456684LL);
	D("Test %llu\n", 12345678919234566847ULL);
	D("Test %c\n", 'c');
	D("Test %p\n", (void *) 0xDEADBEEF);

	D("Test 0x%02X\n", 0x12);
	D("Test 0x%04X\n", 0x1234);
	D("Test 0x%08X\n", 0x12345678);
	D("Test 0x%016llX\n", 0x0123456789ABCDEFULL);

	D("Test %s %s\n", "Two", "Args");
	D("Test %s %s %d\n", "Three", "Args", 12345);
	D("Test %s %s %llu\n", "Three", "Args", 12345678919234566847ULL);
	D("Test %s %s 0x%016llX\n", "Three", "Args", 0x0123456789ABCDEFULL);

	D("Test " PRI_ADDR "\n", (ADDR) ((void *) 0xDEADBEEF));

	D(
		"Test %s %s\n",
		"Two",
		"Long_Long_Long_Long_Long_Long_Long_Long_Long_Long_"
		"Long_Long_Long_Long_Long_Long_Long_Long_Long_Long_"
		"Long_Long_Long_Long_Long_Long_Long_Long_Long_Long_"
	);
	D("%s", "\n");
}

EP3_INTERNAL void test_P2K_EP3_Logger(void) {
	RUN_TEST(test_EP3_API_LGR_Log);
	RUN_TEST(test_EP3_API_LGR_Unicode);

	RUN_TEST(test_EP3_API_LGR_Log_Macros);
}

int main(void) {
	test_P2K_EP3_Logger();
	return RESULT_OK;
}
