# Add a test that runs the specified unit tests module via the console runner.
#
# Full synopsis: km_add_console_runner_test(<test-name> <unit-tests-module-target>)
#
# <test-name>
#   The name of the test. It's passed to 'add_test()'.
#
# <unit-tests-module-target>
#   The target that builds the unit tests module to run.
#
function(km_add_console_runner_test TEST_NAME UNIT_TESTS_MODULE_TARGET)

	if (TEST_NAME STREQUAL "")
		message(FATAL_ERROR "km_add_console_runner_test(): '${TEST_NAME}' is not a valid test name.")
	endif()
	if (NOT TARGET "${UNIT_TESTS_MODULE_TARGET}")
		message(FATAL_ERROR "km_add_console_runner_test(): No target named '${UNIT_TESTS_MODULE_TARGET}' found.")
	endif()

	# If the console runner is being built, then make it part of the default build process.
	# When building the console runner, the unit tests module is built as well.
	get_target_property(_ALIASED_TARGET km::tools::test_console_runner ALIASED_TARGET)
	if(_ALIASED_TARGET)
		set_property(
			TARGET "${_ALIASED_TARGET}"
			PROPERTY EXCLUDE_FROM_ALL FALSE
		)
		add_dependencies("${_ALIASED_TARGET}" "${UNIT_TESTS_MODULE_TARGET}")
	endif()
	add_test(
		NAME "${TEST_NAME}"
		COMMAND km::tools::test_console_runner -m "$<TARGET_FILE:${UNIT_TESTS_MODULE_TARGET}>"
		WORKING_DIRECTORY "$<TARGET_FILE_DIR:km::tools::test_console_runner>"
	)
	message(DEBUG "Added test '${TEST_NAME}' for unit tests module '${UNIT_TESTS_MODULE_TARGET}' using km.test console runner.")

endfunction()
