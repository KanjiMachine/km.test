km_find_package(
	KM.Common
	REQUIRED
)

add_executable(km_test_console_runner)

add_dependencies(
	km_test_console_runner
	km_test_cmake_scripts
)

set_target_properties(
	km_test_console_runner PROPERTIES
	PROJECT_LABEL "Console Runner"
	OUTPUT_NAME "KM.Test.ConsoleRunner"
)

# Make project headers accessible by specifying their path from the source directory.
target_include_directories(km_test_console_runner PRIVATE "${CMAKE_CURRENT_SOURCE_DIR}")

target_link_libraries(
	km_test_console_runner
	PRIVATE
		KM::Common
		km_test
)

km_target_sources(
	km_test_console_runner
	"main.cc"
)

# Provide a public alias that can be used to reference this target.
# We do this because the target is not exported with an export file.
add_executable("${KM_EXPORT_NAMESPACE}Test.ConsoleRunner" ALIAS km_test_console_runner)
