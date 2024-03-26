# Console runner.
km_module_option(
	OPTION_KM_TEST_CONSOLE_RUNNER EXCLUDE
	EXECUTABLE
	DESCRIPTION "Build the console-based test runner tool (km.test.console_runner)."
	OUTPUT_VAR KM_TEST_CONSOLE_RUNNER
)
if(KM_TEST_CONSOLE_RUNNER_ENABLED)
	message(STATUS "Building km.test console runner.")
	add_subdirectory("console_runner")
endif()
