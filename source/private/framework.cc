//!
//! \file   framework.cc
//! \author KanjiMachine
//! \brief  Unit tests test framework.
//!

#include "framework.h"

#include "current_test.h"

namespace km::test
{

log_message log()
{
	return log_message{};
}

void log(char const* t_message, ...)
{
	std::va_list args;
	va_start(args, t_message);
	logv(t_message, args);
	va_end(args);
}

void logv(char const* t_message, std::va_list t_args)
{
	log_message{}(t_message, t_args);
}

const_string_view dir()
{
	if (detail_test::current_test.has_value())
	{
		detail_test::current_test->ensure_working_directory();
		return detail_test::current_test->get_result().working_directory;
	}
	return {};
}

void failure(const_string_view t_file_name, int t_line_number)
{
	if (detail_test::current_test.has_value())
	{
		result& current_result = detail_test::current_test->get_result();
		current_result.succeeded = false;
		current_result.failure_file_name = t_file_name;
		current_result.failure_line_number = t_line_number;
	}
}

bool is_failed() noexcept
{
	if (detail_test::current_test.has_value())
	{
		return !detail_test::current_test->get_result().succeeded;
	}
	return false;
}

}
