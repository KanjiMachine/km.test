//!
//! \file   current_test.h
//! \author KanjiMachine
//! \brief  Per-thread info about the current test.
//!

#pragma once

// C++
#include <optional>
#include <string>

// km.common
#include <km/string_view.h>

#include "system.h"
#include "test.h"

namespace km::test::detail_test
{

//! \brief Struct that describes a running test instance.
class test_instance
{
public:
	//! \brief Create a test instance.
	//! \param t_id The test ID.
	//! \param t_runner The runner object that runs the test.
	//! \param t_base_directory Directory where the test's working directory will be created (if requested).
	test_instance(test_id t_id, runner& t_runner, const_string_view t_base_directory);

	~test_instance();

	//! \brief Get the test ID.
	//! \return The test ID.
	test_id get_id() const { return m_id; }

	//! \brief Get the test runner running this test.
	//! \return The test runner running this test.
	runner& get_runner() const { return m_runner; }

	//! \brief Get the current log indent.
	//! \return The current log indent.
	std::size_t get_log_indent() const { return m_log_indent_level; }

	//! \brief Increase the log indent.
	//! \param t_amount How much to increase the log indent.
	void increase_log_indent(std::size_t t_amount) { m_log_indent_level += t_amount; }

	//! \brief Decrease the log indent.
	//! \param t_amount How much to decrease the log indent.
	void decrease_log_indent(std::size_t t_amount) { m_log_indent_level -= t_amount; }

	//! \brief Create the working directory for this test if it hasn't been done yet.
	//! \details The working directory can be retrieved from the test result object.
	void ensure_working_directory();

	//! \brief Access the result object stored inside this test instance.
	//! \return A reference to the test result object.
	result& get_result() { return m_result; }

private:
	test_id m_id;
	runner& m_runner;
	std::size_t m_log_indent_level;
	const_string_view m_base_directory;
	std::string m_directory;
	result m_result;
};

//! \brief Per-thread information about the test being run.
extern thread_local std::optional<test_instance> current_test;

}
