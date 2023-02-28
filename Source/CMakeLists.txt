find_package(KM.Common REQUIRED)

add_library(km_test)

km_define_api_macro(km_test KM_TEST_API)

set_target_properties(
	km_test PROPERTIES
	PROJECT_LABEL "Test"
	FOLDER "KM"
	OUTPUT_NAME "KM.Test"
	EXPORT_NAME "Test"
)

# Make public headers accessible internally without the public prefix.
set(PUBLIC_PREFIX "Public/KM/Test")
set(PRIVATE_PREFIX "Private")
target_include_directories(
	km_test
	INTERFACE
		"$<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/Public>"
		"$<INSTALL_INTERFACE:Public>"
	PRIVATE
		"${PUBLIC_PREFIX}"
		"${PRIVATE_PREFIX}"
)

target_link_libraries(
	km_test
	PUBLIC
		KM::Common
)

# Determine how we're going to (un)load binary test modules at runtime.
include(CheckIncludeFileCXX)
check_include_file_cxx("Windows.h" HAS_WINDOWS_H)
if(HAS_WINDOWS_H)
	# The system has Windows headers available.
	# We're going to use LoadLibrary()/FreeLibrary() to load/unload test modules.
	target_compile_definitions(
		km_test
		PRIVATE
			"MODULE_LOAD_USE_WINAPI=1"
	)
	message(VERBOSE "Using WinApi LoadLibrary()/FreeLibrary() for dynamic linking binary modules.")
	if(CMAKE_SYSTEM_NAME STREQUAL "CYGWIN")
		# Cygwin with WinApi.
		# WinApi functions expect Windows paths, but Cygwin programs use POSIX paths.
		# We use the API provided by Cygwin itself to convert Cygwin paths to Windows paths.
		target_compile_definitions(
			km_test
			PRIVATE
				"MODULE_LOAD_CYGWIN_WITH_WINAPI=1"
		)
		message(VERBOSE "Using WinApi with Cygwin (requires Cygwin-to-Windows path conversion).")
	endif()
else()
	check_include_file_cxx("dlfcn.h" HAS_POSIX_DLFCN_H)
	if (HAS_POSIX_DLFCN_H)
		# The system has POSIX headers available.
		# We're going to use dlopen()/dlclose() to load/unload test modules.
		target_compile_definitions(
			km_test
			PRIVATE
				"MODULE_LOAD_USE_POSIX_DLFCN=1"
		)
		# <dlfcn.h> requires linking against libdl.
		target_link_libraries(
			km_test
			PRIVATE
				dl
		)
		message(VERBOSE "Using POSIX dlopen()/dlclose() for dynamic linking binary modules.")
	else()
		# Platform is unsupported.
		message(FATAL_ERROR "Couldn't find a suitable dynamic linking facility for (un)loading binary modules. The platform ${CMAKE_SYSTEM_NAME} is not supported.")
	endif()
endif()

# Public sources.
set(
	PUBLIC_SOURCES
	"ILogDevice.h"
	"IScanPolicy.h"
	"Logger.h"
	"Logger.inl"
	"Registration.h"
	"RunnerFramework.h"
	"System.h"
	"System.inl"
	"Test.h"
	"TestFramework.h"
	"TestFramework.inl"
)
list(TRANSFORM PUBLIC_SOURCES PREPEND "${PUBLIC_PREFIX}/")

set(
	PRIVATE_SOURCES
	"CurrentTest.h"
	"FrameworkPrivate.cc"
	"FrameworkPrivate.h"
	"Logger.cc"
	"Module.cc"
	"Module.h"
	"Registration.cc"
	"RunnerFramework.cc"
	"State.cc"
	"State.h"
	"System.cc"
	"Test.cc"
	"TestFramework.cc"
)
list(TRANSFORM PRIVATE_SOURCES PREPEND "${PRIVATE_PREFIX}/")

target_sources(
	km_test

	PUBLIC FILE_SET HEADERS
	BASE_DIRS "Public"
	FILES ${PUBLIC_SOURCES}

	PRIVATE
	${PRIVATE_SOURCES}
)

# Create IDE filters for source files, based on their path.
source_group(
	TREE "${CMAKE_CURRENT_SOURCE_DIR}/${PUBLIC_PREFIX}"
	PREFIX "Public sources"
	FILES ${PUBLIC_SOURCES}
)
source_group(
	TREE "${CMAKE_CURRENT_SOURCE_DIR}/${PRIVATE_PREFIX}"
	PREFIX "Private sources"
	FILES ${PRIVATE_SOURCES}
)

km_install_target(km_test)

add_dependencies(
	km_test
	km_cmake
)
