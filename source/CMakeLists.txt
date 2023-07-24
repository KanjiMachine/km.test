find_package(km.common REQUIRED)

add_library(km_test)

km_define_api_macro(km_test KM_TEST_API)

set_target_properties(
	km_test PROPERTIES
	PROJECT_LABEL "test"
	FOLDER "km"
	OUTPUT_NAME "km.test"
	# Custom property that provides the name of the directory that test tools search by default.
	KM_TEST_DEFAULT_UNIT_TESTS_DIRECTORY_NAME "unit-tests"
)
# The property KM_TEST_DEFAULT_UNIT_TESTS_DIRECTORY_NAME must be exported in order to be available for external targets.
set_property(
	TARGET km_test
	APPEND PROPERTY EXPORT_PROPERTIES "KM_TEST_DEFAULT_UNIT_TESTS_DIRECTORY_NAME"
)

# Make public headers accessible internally without the public prefix.
set(PUBLIC_PREFIX "public/km/test")
set(PRIVATE_PREFIX "private")
target_include_directories(
	km_test
	INTERFACE
		"$<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/public>"
		"$<INSTALL_INTERFACE:${CMAKE_INSTALL_INCLUDEDIR}>"
	PRIVATE
		"${PUBLIC_PREFIX}"
		"${PRIVATE_PREFIX}"
)

target_link_libraries(
	km_test
	PUBLIC
		km::common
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
	"framework.h"
	"framework.inl"
	"scan_policy.h"
	"log_message.h"
	"log_message.inl"
	"registration.h"
	"system.h"
	"system.inl"
)
list(TRANSFORM PUBLIC_SOURCES PREPEND "${PUBLIC_PREFIX}/")

# Private sources.
set(
	PRIVATE_SOURCES
	"current_test.cc"
	"current_test.h"
	"framework.cc"
	"log_message.cc"
	"module.cc"
	"module.h"
	"registration.cc"
	"state.cc"
	"state.h"
	"system.cc"
	"test.cc"
	"test.h"
)
list(TRANSFORM PRIVATE_SOURCES PREPEND "${PRIVATE_PREFIX}/")

target_sources(
	km_test
	PUBLIC FILE_SET HEADERS
		BASE_DIRS "public"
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

add_dependencies(
	km_test
	km_cmake
)

km_install_target(
	km_test
	EXPORT_NAME km::test
)
