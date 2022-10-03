km_find_package(
	KM.Common
	REQUIRED
)

add_library(km_test)

km_define_export_macro(km_test KM_TEST_API)

set_target_properties(
	km_test PROPERTIES
	PROJECT_LABEL "Test"
	OUTPUT_NAME "KM.Test"
	EXPORT_NAME "Test"
)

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
	"LogDevice.cc"
	"LogDevice.h" PUBLIC_HEADER
	"RunnerFramework.cc"
	"RunnerFramework.h" PUBLIC_HEADER
	"Test.cc"
	"Test.h" PUBLIC_HEADER
	"TestFramework.h" PUBLIC_HEADER
	"TestFramework.inl" PUBLIC_HEADER
)

# We don't have a per-target export file, as KM.Common defines only one target.
km_install_target(km_test NO_EXPORT)

# This is the only component of this project, so the main export file is be the component export file.
install(
	EXPORT "${PROJECT_NAME}.Test"
	DESTINATION "${KM_CMAKE_INSTALL_PREFIX}"
	NAMESPACE "${KM_EXPORT_NAMESPACE}"
	FILE "${PROJECT_NAME}-config.cmake"
)
