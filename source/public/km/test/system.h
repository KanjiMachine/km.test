//!
//! @file   km/test/system.h
//! @author KanjiMachine
//! @brief  Unit tests system and API for runners.
//!

#pragma once

// C++
#include <cstdint>
#include <vector>

// km.common
#include <km/id.h>
#include <km/string_view.h>

#include "scan_policy.h"

namespace km::test
{

class KM_TEST_API system
{
public:
	system();
	~system();

private:
	void* m_state;
};

enum class id_category
{
	module,
	test
};

//! @brief ID type for test module objects managed by the library.
using module_id = id<id_category, id_category::module>;

//! @brief ID type for test objects managed by the library.
using test_id = id<id_category, id_category::test>;

//! @brief The result of a test.
struct result
{
	//! @brief Whether the test was successful or not.
	bool succeeded = false;
	//! @brief In case of failure, whether the test failed with an unhandled exception or not.
	bool failed_with_exception = false;
	//! @brief In case of failure, it contains the name of the file where the test failed; otherwise its value is unspecified.
	const_string_view failure_file_name;
	//! @brief In case of failure, it contains the line number of the file where the test failed; otherwise its value is unspecified.
	int failure_line_number = -1;
	//! @brief In case of failure with unhandled exception, it contains the message embedded in the exception object.
	//! The message is provided only if the exception is based on std::exception.
	const_string_view exception_message;
	//! @brief The amount of time that the test took to complete the execution, in nanoseconds.
	std::uint_least64_t duration_ns = 0;

	explicit operator bool() const { return succeeded; }
};

//! @brief Interface for test runners.
class runner
{
public:
	virtual ~runner() {}

	//! @brief Callback invoked when a test logs a message.
	//! @param t_id ID of the test.
	//! @param t_message The message to log.
	virtual void on_log(test_id t_id, const_string_view t_message) = 0;

	//! @brief Callback invoked when the execution of a test starts.
	//! @param t_id ID of the test being executed.
	virtual void on_test_begin(test_id t_id) = 0;

	//! @brief Callback invoked when the execution of a test has terminated.
	//! @param t_id ID of the test that has been executed.
	//! @param t_result The result of such execution.
	virtual void on_test_end(test_id t_id, result const& t_result) = 0;

	//! @brief Callback invoked when there's an attempt to execute a non-existing test.
	//! @param t_id The invalid test ID.
	virtual void on_invalid_test_id(test_id t_id) = 0;

	//! @brief Callback invoked before a test module is being loaded.
	//! @param t_id ID of the module being loaded.
	virtual void on_before_module_load(module_id t_id) = 0;

	//! @brief Callback invoked after a test module has been loaded.
	//! @param t_id ID of the module that has been loaded.
	virtual void on_after_module_load(module_id t_id) = 0;

	//! @brief Callback invoked before a test module is being unloaded.
	//! @param t_id ID of the module being unloaded.
	virtual void on_before_module_unload(module_id t_id) = 0;

	//! @brief Callback invoked after a test module has been unloaded.
	//! @param t_id ID of the module that has been unloaded.
	virtual void on_after_module_unload(module_id t_id) = 0;
};

//! @brief Get the list of scanned test modules.
//! @return A vector containing the IDs of the scanned modules.
KM_TEST_API std::vector<module_id> get_modules();

//! @brief Get the list of available tests.
//! @return A vector containing the IDs of the available tests.
KM_TEST_API std::vector<test_id> get_tests();

//! @brief Get the absolute path of a test module.
//! @param t_id The module ID.
//! @return The absolute path of the test module on success; an empty string otherwise.
KM_TEST_API const_string_view get_module_path(module_id t_id);

//! @brief Get the name of a test.
//! @param t_id The test ID.
//! @return The name of the test on success; an empty string otherwise.
KM_TEST_API const_string_view get_test_name(test_id t_id);

//! @brief Run a selection of tests.
//! The tests are executed in the exact same order as provided.
//! @param t_tests IDs of the tests to run.
//! @param t_work_directory The work directory that tests can use (obtained via km::test::dir() inside a test).
//! @param t_runner The runner that will process the results of the tests.
KM_TEST_API void run_tests(span<test_id const> t_tests, const_string_view t_work_directory, runner& t_runner);

//! @brief Scan a test module for tests.
//! @param t_module_path Path to the test module to scan.
//! @return The ID of the scanned module on success; an invalid ID otherwise.
KM_TEST_API module_id scan_module(const_string_view t_module_path);

//! @brief Scan the given directory for test modules.
//! @param t_directory_path Path to the directory to scan.
//! @param t_scan_policy The scan policy to use.
KM_TEST_API void scan_directory(const_string_view t_directory_path, scan_policy& t_scan_policy);

//! @brief Scan the given directory for test modules.
//! This overload passes a default-constructed scan policy object to scan_directory(const_string_view, scan_policy&).
//! @tparam ScanPolicy The scan policy class to use.
//! @param t_directory_path Path to the directory to scan.
template<typename ScanPolicy = scan_policies::load_all, typename = std::enable_if_t<std::is_default_constructible_v<ScanPolicy>>>
void scan_directory(const_string_view t_directory);

//! @brief Unload all the loaded test modules.
KM_TEST_API void reset();

}

#include "system.inl"
