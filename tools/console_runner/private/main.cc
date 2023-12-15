//!
//! @file   main.cc
//! @author KanjiMachine
//! @brief  Unit tests console runner program entry point.
//!

// C++
#include <algorithm>
#include <chrono>
#include <filesystem>
#include <functional>
#include <iomanip>
#include <iostream>
#include <random>
#include <string>
#include <vector>

// km.common
#include <km/command_line/parser.h>
#include <km/string_view_utils.h>

// km.test
#include <km/test/system.h>

namespace km::test::console_runner
{

//! @brief Info about failed tests.
struct failed_test_info
{
	//! @brief Id of the failed test.
	test_id id;
	//! @brief If true, then the test failed with an exception.
	bool failed_with_exception;
	//! @brief Name of the file where the failure was triggered.
	std::string failure_file_name;
	//! @brief Line number where the failure was triggered.
	int failure_line_number;
	//! @brief The exception's message (if the test failed with an exception).
	std::string exception_message;

	failed_test_info(test_id t_id, result const& t_result) :
		id{ t_id },
		failed_with_exception{ t_result.failed_with_exception },
		failure_file_name{ to_std_string(t_result.failure_file_name) },
		failure_line_number{ t_result.failure_line_number },
		exception_message{ to_std_string(t_result.exception_message) }
	{
	}
};

//! @brief Test runner implementation.
class runner : public test::runner
{
public:
	runner() :
		m_failed_tests{},
		m_total_duration_ns{ 0 }
	{
	}

	//! @brief Get info about the failed tests.
	//! @return A vector containing info about the failed tests.
	std::vector<failed_test_info> const& get_failed_tests() const { return m_failed_tests; }

	//! @brief Get the total duration of the tests.
	//! @return The total duration of the tests in nanoseconds.
	std::chrono::nanoseconds get_total_duration() const
	{
		return std::chrono::nanoseconds{ m_total_duration_ns };
	}

	// runner
	virtual void on_log(test_id /*t_id*/, const_string_view t_message) override
	{
		std::cout << "- " << t_message << std::endl;
	}

	virtual void on_test_begin(test_id t_id) override
	{
		std::cout << "Running test '" << get_test_name(t_id) << "'..." << std::endl;
	}

	virtual void on_test_end(test_id t_id, result const& t_result) override
	{
		const_string_view const test_name = get_test_name(t_id);
		m_total_duration_ns += t_result.duration_ns;
		auto const duration_ms = std::chrono::duration_cast<std::chrono::milliseconds>(std::chrono::nanoseconds(t_result.duration_ns)).count();
		if (t_result)
		{
			std::cout << "Test '" << test_name << "' SUCCEEDED after " << duration_ms << "ms.\n";
		}
		else
		{
			failed_test_info const& last_failure = m_failed_tests.emplace_back(t_id, t_result);

			std::cout << "Test '" << test_name << "' FAILED after " << duration_ms << "ms at file ";
			if (last_failure.failure_file_name.empty())
			{
				std::cout << "<unknown>";
			}
			else
			{
				std::cout << "'" << last_failure.failure_file_name << "'";
			}
			std::cout << ", line ";
			if (last_failure.failure_line_number < 0)
			{
				std::cout << "<unknown>";
			}
			else
			{
				std::cout << last_failure.failure_line_number;
			}
			if (last_failure.failed_with_exception)
			{
				if (last_failure.exception_message.empty())
				{
					std::cout << ", with an unknown exception";
				}
				else
				{
					std::cout << ", with exception: '" << last_failure.exception_message << "'";
				}
			}
			std::cout << ".\n";
		}

		std::cout << std::endl;
	}

	virtual void on_invalid_test_id(test_id /*t_id*/) override
	{
		// Unhandled.
	}

	virtual void on_before_module_load(module_id /*t_id*/) override
	{
		// Unhandled.
	}

	virtual void on_after_module_load(module_id t_id) override
	{
		std::cout << "Loaded test module '" << get_module_path(t_id) << "'.\n" << std::endl;
	}

	virtual void on_before_module_unload(module_id /*t_id*/) override
	{
		// Unhandled.
	}

	virtual void on_after_module_unload(module_id t_id) override
	{
		std::cout << "Unloaded test module '" << get_module_path(t_id) << "'.\n" << std::endl;
	}
	// ~runner

private:
	std::vector<failed_test_info> m_failed_tests;
	std::uint_least64_t m_total_duration_ns;
};

//! @brief Default directory where unit test modules will be searched.
constexpr const_string_view default_unit_tests_dir = KM_TEST_CONSOLE_RUNNER_DEFAULT_UNIT_TESTS_DIR;
//! @brief Default working directory for unit tests.
constexpr const_string_view default_work_dir = "."_sv;

//! @brief Parsed command line options.
struct command_line_options
{
	//! @brief If true, then tests will be shuffled and executed in random order.
	bool shuffle = false;
	//! @brief List of test modules to scan.
	std::vector<const_string_view> modules_to_scan;
	//! @brief List of directories to scan (non-recursively) for test modules.
	std::vector<const_string_view> directories_to_scan;
	//! @brief List of directories to scan recursively for test modules.
	std::vector<const_string_view> directories_to_scan_recursively;
	//! @brief Path to the working directory for unit tests.
	const_string_view work_dir = default_work_dir;
};

//! @brief Convert a string view to std::filesystem::path.
//! @param t_string The string view to convert.
//! @return The string view as std::filesystem::path.
std::filesystem::path to_path(const_string_view t_string)
{
	return { t_string.begin(), t_string.end() };
}

//! @brief Application entry point.
//! @param t_argc The amount of command line arguments.
//! @param t_argv The command line arguments vector.
//! @return true on application success; false otherwise.
bool main(int t_argc, char** t_argv)
{
	command_line_options options{};
	if (t_argc > 0)
	{
		command_line::parser<command_line_options> command_line_parser(to_string_view(t_argv[0]), std::cerr);

		command_line_parser.set_program_title("km.test console runner"_sv);
		command_line_parser.set_program_description(
			"Utility program that loads unit tests from test modules and executes them.\n"
			"The execution can be customized through options."_sv);

		command_line_parser.add_help_option();
		command_line_parser.set_help_output_stream(std::cout);

		command_line_parser.add_optional_flag(&command_line_options::shuffle)
			.with_description("Execute the unit tests in a random order."_sv)
			.with_short_option('s')
			.with_long_option("shuffle"_sv);

		command_line_parser.add_optional_argument(&command_line_options::modules_to_scan, "module-path"_sv)
			.with_description("Add <module-path> to the list of unit test modules to load."_sv)
			.with_short_option('m')
			.with_long_option("module"_sv);

		command_line_parser.add_optional_argument(&command_line_options::directories_to_scan, "directory-path"_sv)
			.with_description("Add <directory-path> to the list of directories to scan for unit test modules."_sv)
			.with_short_option('d')
			.with_long_option("directory"_sv);

		command_line_parser.add_optional_argument(&command_line_options::directories_to_scan_recursively, "directory-path"_sv)
			.with_description("Add <directory-path> to the list of directories to scan for unit test modules. <directory-path> will be scanned recursively."_sv)
			.with_short_option('D')
			.with_long_option("directory-recursive"_sv);

		command_line_parser.add_optional_argument(&command_line_options::work_dir, "directory"_sv)
			.with_description("Override the working directory for unit tests."_sv)
			.with_short_option('w')
			.with_long_option("working-directory"_sv);

		command_line_parser.set_program_foot_notes("If no module or directory is specified with -m or -d, then the program will behave as if the single optional argument \"-d 'UnitTests'\" was specified."_sv);

		switch (command_line_parser.parse(options, t_argv + 1))
		{
		case command_line::parse_result::success:
			break;

		case command_line::parse_result::help:
			// Stop here.
			return true;

		default:
			return false;
		}
	}

	std::error_code error;

	// Determine the working directory for unit tests.
	std::string const work_dir = std::filesystem::absolute(to_path(options.work_dir), error).string();
	if (error)
	{
		std::cerr << "Error: Failed to determine the work directory for unit tests.";
		return false;
	}

	if (options.modules_to_scan.empty() && options.directories_to_scan.empty() && options.directories_to_scan_recursively.empty())
	{
		// Scan the default directory.
		options.directories_to_scan.emplace_back(default_unit_tests_dir);
	}

	// Init the test system.
	system const test_system;

	// Scan the modules in the module list first.
	for (const_string_view module_path : options.modules_to_scan)
	{
		std::filesystem::path const absolute_path = std::filesystem::absolute(to_path(module_path));
		std::cout << "Scanning unit test module '" << absolute_path.string() << "'...\n";
		scan_module(module_path);
	}

	// Then, scan the directories in the directory list.
	for (const_string_view directory_path : options.directories_to_scan)
	{
		std::filesystem::path const absolute_path = std::filesystem::absolute(to_path(directory_path));
		std::cout << "Scanning directory '" << absolute_path.string() << "'...\n";
		scan_directory<scan_policies::load_non_recursive>(directory_path);
	}

	// Then, the directories in the recursive directory list.
	for (const_string_view directory_path : options.directories_to_scan_recursively)
	{
		std::filesystem::path const absolute_path = std::filesystem::absolute(to_path(directory_path));
		std::cout << "Scanning directory '" << absolute_path.string() << "' recursively...\n";
		scan_directory<scan_policies::load_all>(directory_path);
	}

	// Print which modules have been loaded.
	std::vector<module_id> const modules = get_modules();
	std::vector<test_id> tests = get_tests();
	if (modules.size() > 0)
	{
		std::cout << "Found " << tests.size() << " unit test" << ((tests.size() != 1) ? "s" : "") << " in " << modules.size() << " module" << ((modules.size() != 1) ? "s" : "") << ":\n";
		for (module_id id : modules)
		{
			// Print the path relative from the unit tests directory.
			std::filesystem::path const absolute_path = std::filesystem::absolute(to_path(get_module_path(id)));
			std::cout << "- " << absolute_path.string() << "\n";
		}
	}
	else
	{
		std::cout << "No unit test modules loaded.\n";
	}

	// Early out if there's no test to run.
	if (tests.empty())
	{
		std::cout << "No tests to run. Make sure the test modules have been placed in the unit tests directory, then re-run this program." << std::endl;
		return true;
	}

	if (options.shuffle)
	{
		// Shuffle the tests to randomize the execution order.
		std::cout << "The tests will be executed in a random order." << std::endl;
		std::shuffle(tests.begin(), tests.end(), std::mt19937{ std::random_device{}() });
	}
	else
	{
		// Sort tests by name, in order to have a stable, reproducible order.
		// The order is not really lexicographic, but it doesn't really matter as long as it's stable.
		std::cout << "The tests will be executed in lexicographic-ish order." << std::endl;
		std::sort(
			tests.begin(),
			tests.end(),
			[](test_id const& t_left, test_id const& t_right)
			{
				return get_test_name(t_left) < get_test_name(t_right);
			}
		);
	}

	std::cout << std::endl;

	// Run the tests.
	runner test_runner;
	run_tests(to_span(tests), to_const_string_view(work_dir), test_runner);

	// Print some stats.
	std::vector<failed_test_info> const& failed_tests = test_runner.get_failed_tests();
	std::size_t const test_count = tests.size();
	std::size_t const successful_tests_count = test_count - failed_tests.size();
	auto const total_test_duration_ms = std::chrono::duration_cast<std::chrono::milliseconds>(test_runner.get_total_duration()).count();
	float const success_rate = ((test_count > 0) ? (float(successful_tests_count) / float(test_count)) : 1.f) * 100.f;
	std::cout << "All tests have been run. Here are some stats:\n"
		"  Successful tests: " << successful_tests_count << "/" << test_count << "\n"
		"  Success rate: " << std::setprecision(2) << std::fixed << success_rate << "%\n"
		"  Total time: " << total_test_duration_ms << "ms\n";
	if (!failed_tests.empty())
	{
		std::cout << "The following tests have failed:\n";
		for (failed_test_info const& info : failed_tests)
		{
			std::cout << "- '" << get_test_name(info.id) << "'\n    File ";
			if (info.failure_file_name.empty())
			{
				std::cout << "<unknown>";
			}
			else
			{
				std::cout << "'" << info.failure_file_name << "'";
			}
			std::cout << ", line ";
			if (info.failure_line_number < 0)
			{
				std::cout << "<unknown>";
			}
			else
			{
				std::cout << info.failure_line_number;
			}
			std::cout << "\n";
			if (info.failed_with_exception)
			{
				if (info.exception_message.empty())
				{
					std::cout << "      with an unknown exception\n";
				}
				else
				{
					std::cout << "      with exception '" << info.exception_message << "'\n";
				}
			}
		}
	}
	std::cout.flush();

	return (successful_tests_count == test_count);
}

}

int main(int t_argc, char** t_argv)
{
	return km::test::console_runner::main(t_argc, t_argv) ? EXIT_SUCCESS : EXIT_FAILURE;
}
