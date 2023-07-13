//!
//! @file   framework.cc
//! @author KanjiMachine
//! @brief  Unit tests test framework.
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
	detail_test::_current_test* const info = detail_test::current_test.get();
	if (info)
	{
		return info->work_dir;
	}

	return {};
}

void failure(const_string_view t_file_name, int t_line_number)
{
	detail_test::_current_test* const info = detail_test::current_test.get();
	if (info)
	{
		info->current_result.succeeded = false;
		info->current_result.failure_file_name = t_file_name;
		info->current_result.failure_line_number = t_line_number;
	}
}

bool is_failed()
{
	detail_test::_current_test* const info = detail_test::current_test.get();
	if (info)
	{
		return !info->current_result.succeeded;
	}

	return false;
}

}
