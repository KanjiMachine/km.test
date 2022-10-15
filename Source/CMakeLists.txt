km_find_package(
	KM.Common
	REQUIRED
)

include(CheckIncludeFileCXX)

add_library(km_test)

add_dependencies(
	km_test
	km_test_cmake_scripts
)

km_define_export_macro(km_test KM_TEST_API)

set_target_properties(
	km_test PROPERTIES
	PROJECT_LABEL "Test"
	OUTPUT_NAME "KM.Test"
	EXPORT_NAME "Test"
)

# Determine how we're going to (un)load binary test modules at runtime.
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

# Make project headers accessible by specifying their path from the source directory.
target_include_directories(km_test PRIVATE "${CMAKE_CURRENT_SOURCE_DIR}")

target_link_libraries(
	km_test
	PUBLIC
		KM::Common
)

km_target_sources(
	km_test
	INCLUDE_PREFIX "KM/Test"
	"FrameworkPrivate.cc"
	"FrameworkPrivate.h"
	"ILogDevice.h" PUBLIC_HEADER
	"Logger.cc"
	"Logger.h" PUBLIC_HEADER
	"Logger.inl" PUBLIC_HEADER
	"Module.cc"
	"Module.h"
	"Registration.cc"
	"Registration.h" PUBLIC_HEADER
	"Registration.inl" PUBLIC_HEADER
	"RunnerFramework.cc"
	"RunnerFramework.h" PUBLIC_HEADER
	"Test.cc"
	"Test.h" PUBLIC_HEADER
	"TestFramework.cc"
	"TestFramework.h" PUBLIC_HEADER
	"TestFramework.inl" PUBLIC_HEADER
	"TestPrivate.cc"
	"TestPrivate.h"
)

# We don't have a per-target export file, as KM.Test installs only one target.
km_install_target(km_test NO_EXPORT)

# This is the only component of this project, so the main export file is be the component export file.
install(
	EXPORT "${PROJECT_NAME}.Test"
	DESTINATION "${KM_CMAKE_INSTALL_PREFIX}"
	NAMESPACE "${KM_EXPORT_NAMESPACE}"
	FILE "${PROJECT_NAME}-config.cmake"
)
