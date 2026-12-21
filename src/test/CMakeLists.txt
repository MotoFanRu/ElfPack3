cmake_minimum_required(VERSION 3.15)
project(ElfPack3 VERSION 0.1.0 LANGUAGES C)

set(CMAKE_C_STANDARD 99)
set(CMAKE_C_STANDARD_REQUIRED ON)
set(CMAKE_C_EXTENSIONS OFF)

# TODO: SIZEOF VOID_P

add_compile_options(
	-m32
	-Wall
	-Wextra
	-Wpedantic
	-funsigned-char
	-fshort-enums
	-fshort-wchar
	-fpack-struct=4
)

add_link_options(
	-m32
)

# TODO: Resort sources.
add_library(${PROJECT_NAME} STATIC
	${CMAKE_CURRENT_SOURCE_DIR}/../P2K_EP3_Base.c
	${CMAKE_CURRENT_SOURCE_DIR}/../P2K_EP3_BIN_Entry.c
	${CMAKE_CURRENT_SOURCE_DIR}/../P2K_EP3_BIN_Loader.c
	${CMAKE_CURRENT_SOURCE_DIR}/../P2K_EP3_CFG_Config.c
	${CMAKE_CURRENT_SOURCE_DIR}/../P2K_EP3_DEF_Library.c
	${CMAKE_CURRENT_SOURCE_DIR}/../P2K_EP3_ELF_Entry.c
	${CMAKE_CURRENT_SOURCE_DIR}/../P2K_EP3_ELF_Loader.c
	${CMAKE_CURRENT_SOURCE_DIR}/../P2K_EP3_ELF_SO_Loader.c
	${CMAKE_CURRENT_SOURCE_DIR}/../P2K_EP3_Env_Vars.c
	${CMAKE_CURRENT_SOURCE_DIR}/../P2K_EP3_Events.c
	${CMAKE_CURRENT_SOURCE_DIR}/../P2K_EP3_Exec_Manager.c
	${CMAKE_CURRENT_SOURCE_DIR}/../P2K_EP3_File_System.c
	${CMAKE_CURRENT_SOURCE_DIR}/../P2K_EP3_Host_Stubs.c
	${CMAKE_CURRENT_SOURCE_DIR}/../P2K_EP3_Keyboard.c
	${CMAKE_CURRENT_SOURCE_DIR}/../P2K_EP3_Logger.c
	${CMAKE_CURRENT_SOURCE_DIR}/../P2K_EP3_Memory.c
	${CMAKE_CURRENT_SOURCE_DIR}/../P2K_EP3_Task_Reactor.c
	${CMAKE_CURRENT_SOURCE_DIR}/../P2K_EP3_Viewer.c
)

target_include_directories(${PROJECT_NAME} PUBLIC
	${CMAKE_CURRENT_SOURCE_DIR}/../../sdk
)

target_compile_definitions(${PROJECT_NAME} PUBLIC
	__P2K__
	P2K
	FTR_ARM
	FTR_THUMB_MODE
	FTR_LITTLE_ENDIAN
	FTR_ARM7
	FTR_NEPTUNE
	FTR_NEPTUNE_LT_LCA
	FTR_ELF_LDR
	FTR_C330
	FTR_DEBUG
	FTR_ALLOC_SUAPI
	FTR_EP3_PHONE="C330"
	FTR_EP3_FIRMWARE="TA02_G_06.03.25R"
	FTR_EP3_VERSION="v1.0 10-Nov-2025"
	FTR_HOST_BUILD
	FTR_DONT_DEFINE_SDK_C_STD_TYPES
	FTR_DONT_DEFINE_SDK_NULL
	FTR_DONT_DEFINE_LIMITS
	FTR_DONT_DEFINE_C_STD_VA_ARGS
	FTR_DONT_DEFINE_VISIBILITY_MACROS
)

include(CTest)

# TODO: Resort tests.
if(BUILD_TESTING)
	function(add_p2k_ep3_test target_name test_name)
		add_executable(${target_name} test_${test_name}.c)
		target_link_libraries(${target_name} PRIVATE ${PROJECT_NAME})
		add_test(
			NAME ${test_name}
			WORKING_DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR}/res
			COMMAND ${target_name}
		)
	endfunction()

	add_p2k_ep3_test(test_bsg P2K_EP3_Base)
	add_p2k_ep3_test(test_bne P2K_EP3_BIN_Entry)
	add_p2k_ep3_test(test_bin P2K_EP3_BIN_Loader)
	add_p2k_ep3_test(test_cfg P2K_EP3_CFG_Config)
	add_p2k_ep3_test(test_def P2K_EP3_DEF_Library)
	add_p2k_ep3_test(test_ent P2K_EP3_ELF_Entry)

	add_p2k_ep3_test(test_env P2K_EP3_Env_Vars)
	add_p2k_ep3_test(test_evt P2K_EP3_Events)
	add_p2k_ep3_test(test_ecm P2K_EP3_Exec_Manager)
	add_p2k_ep3_test(test_fst P2K_EP3_File_System)
	add_p2k_ep3_test(test_hst P2K_EP3_Host_Stubs)
	add_p2k_ep3_test(test_kbd P2K_EP3_Keyboard)
	add_p2k_ep3_test(test_log P2K_EP3_Logger)
	add_p2k_ep3_test(test_mem P2K_EP3_Memory)
	add_p2k_ep3_test(test_pfw P2K_EP3_PFW_Version)
	add_p2k_ep3_test(test_tar P2K_EP3_Task_Reactor)
	add_p2k_ep3_test(test_vwr P2K_EP3_Viewer)

	add_p2k_ep3_test(test_elf P2K_EP3_ELF_Loader)
	add_p2k_ep3_test(test_eso P2K_EP3_ELF_SO_Loader)

endif()
