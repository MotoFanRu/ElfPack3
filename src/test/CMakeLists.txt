cmake_minimum_required(VERSION 3.15)
project(ElfPack3 VERSION 0.1.0 LANGUAGES C)

set(CMAKE_C_STANDARD 99)
set(CMAKE_C_STANDARD_REQUIRED ON)
set(CMAKE_C_EXTENSIONS OFF)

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

add_library(${PROJECT_NAME} STATIC
	${CMAKE_CURRENT_SOURCE_DIR}/../P2K_EP3_APP_Viewer.c
	${CMAKE_CURRENT_SOURCE_DIR}/../P2K_EP3_HW_Keyboard.c
	${CMAKE_CURRENT_SOURCE_DIR}/../P2K_EP3_File_System.c
	${CMAKE_CURRENT_SOURCE_DIR}/../P2K_EP3_BIN_Loader.c
	${CMAKE_CURRENT_SOURCE_DIR}/../P2K_EP3_BIN_Entry.c
	${CMAKE_CURRENT_SOURCE_DIR}/../P2K_EP3_Host_Stubs.c
	${CMAKE_CURRENT_SOURCE_DIR}/../P2K_EP3_Memory.c
#	${CMAKE_CURRENT_SOURCE_DIR}/../P2K_EP3_DEF_Library.c
#	${CMAKE_CURRENT_SOURCE_DIR}/../P2K_EP3_CFG_Common.c
)

target_include_directories(${PROJECT_NAME} PUBLIC
	${CMAKE_CURRENT_SOURCE_DIR}/../../sdk
)

target_compile_definitions(${PROJECT_NAME} PUBLIC
	__P2K__
	P2K
	FTR_ARM
	FTR_THUMB_MODE
	FTR_BIG_ENDIAN
	FTR_ARM7
	FTR_NEPTUNE
	FTR_NEPTUNE_LT_LCA
	FTR_ELF_LDR
	FTR_C330
	FTR_DEBUG
	FTR_ALLOC_SUAPI
	FTR_LOAD_TO_ADDR=0x1106B030
	FTR_EP3_PHONE="C330"
	FTR_EP3_FIRMWARE="TA02_G_06.03.25R_elf"
	FTR_EP3_VERSION="v1.0 10-Nov-2025"
	FTR_HOST_BUILD
	FTR_DONT_DEFINE_SDK_CLIKE_TYPES
	FTR_DONT_DEFINE_SDK_NULL
	FTR_DONT_DEFINE_LIMITS
	FTR_DONT_DEFINE_C_STD_VA_ARGS
	FTR_DONT_DEFINE_VISIBILITY_MACROS
)

include(CTest)

if(BUILD_TESTING)
#	add_executable(test_be test_P2K_EP3_BIN_Entry.c)
#	target_link_libraries(test_be PRIVATE ${PROJECT_NAME})
#	add_test(NAME P2K_EP3_BIN_Entry WORKING_DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR}/res COMMAND test_be)

	add_executable(test_av test_P2K_EP3_APP_Viewer.c)
	target_link_libraries(test_av PRIVATE ${PROJECT_NAME})
	add_test(NAME P2K_EP3_APP_Viewer WORKING_DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR}/res COMMAND test_av)

	add_executable(test_kb test_P2K_EP3_HW_Keyboard.c)
	target_link_libraries(test_kb PRIVATE ${PROJECT_NAME})
	add_test(NAME P2K_EP3_HW_Keyboard WORKING_DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR}/res COMMAND test_kb)

	add_executable(test_hs test_P2K_EP3_Host_Stubs.c)
	target_link_libraries(test_hs PRIVATE ${PROJECT_NAME})
	add_test(NAME P2K_EP3_Host_Stubs WORKING_DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR}/res COMMAND test_hs)

	add_executable(test_fs test_P2K_EP3_File_System.c)
	target_link_libraries(test_fs PRIVATE ${PROJECT_NAME})
	add_test(NAME P2K_EP3_File_System WORKING_DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR}/res COMMAND test_fs)

#	add_executable(test_mem test_P2K_EP3_Memory.c)
#	target_link_libraries(test_mem PRIVATE ${PROJECT_NAME})
#	add_test(NAME P2K_EP3_Memory WORKING_DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR}/res COMMAND test_mem)
#
#	add_executable(test_cmp test_P2K_EP3_Component.c)
#	target_link_libraries(test_cmp PRIVATE ${PROJECT_NAME})
#	add_test(NAME P2K_EP3_Component WORKING_DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR}/res COMMAND test_cmp)
#
#	add_executable(test_cfg test_P2K_EP3_CFG_Common.c)
#	target_link_libraries(test_cfg PRIVATE ${PROJECT_NAME})
#	add_test(NAME P2K_EP3_CFG_Common WORKING_DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR}/res COMMAND test_cfg)
#
#	add_executable(test_def test_P2K_EP3_DEF_Library.c)
#	target_link_libraries(test_def PRIVATE ${PROJECT_NAME})
#	add_test(NAME P2K_EP3_DEF_Library WORKING_DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR}/res COMMAND test_def)
endif()
