//!
//! @file   current_test.h
//! @author KanjiMachine
//! @brief  Per-thread info about the current test.
//!

#pragma once

// C++
#include <memory>

// km.common
#include <km/string_view.h>

#include "system.h"
#include "test.h"

namespace km::test::detail_test
{

struct _current_test
{
	test_id current_test_id;
	runner& current_runner;
	std::size_t log_indent_level;
	const_string_view work_dir;
	result current_result;

	_current_test(test_id t_id, runner& t_runner, const_string_view t_work_dir) :
		current_test_id{ t_id },
		current_runner{ t_runner },
		log_indent_level{ 0 },
		work_dir{ t_work_dir },
		current_result{}
	{
	}
};

extern thread_local std::unique_ptr<_current_test> current_test;

}
