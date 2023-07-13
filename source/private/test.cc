//!
//! @file   test.cc
//! @author KanjiMachine
//! @brief  Unit test object.
//!

#include "test.h"

// C++
#include <chrono>
#include <exception>

// km.common
#include <km/string_view_utils.h>

#include "current_test.h"
#include "module.h"
#include "state.h"

namespace km::test::detail_test
{

test::test(const_string_view t_test_name, module_id t_owning_module_id) :
	m_name{ to_std_string(t_test_name) },
	m_owning_module_id{ t_owning_module_id },
	m_executor{ nullptr }
{
}

test_id test::get_id() const noexcept
{
	return test_id{ reinterpret_cast<std::uintptr_t>(this) };
}

bool test::update_executor(executor_callback t_executor) noexcept
{
	if (m_executor)
	{
		return false;
	}

	m_executor = t_executor;
	return true;
}

void test::clear_executor() noexcept
{
	m_executor = nullptr;
}

void test::run(const_string_view t_work_dir, runner& t_runner)
{
	if (m_executor == nullptr)
	{
		// The module that owns the test might not be loaded. Load it to get the executor.
		load_owning_module(t_runner);
		if (m_executor == nullptr)
		{
			// The test doesn't actually belong to the module. This should not happen.
			return;
		}
	}

	// Don't run another test in the same thread.
	if (detail_test::current_test)
	{
		return;
	}

	detail_test::current_test = std::make_unique<_current_test>(get_id(), t_runner, t_work_dir);
	result& current_result = detail_test::current_test->current_result;
	current_result.succeeded = true;

	t_runner.on_test_begin(get_id());

	// Any test that throws an unhandled exception is considered as failed.
	std::chrono::steady_clock::time_point start_time, end_time;
	std::string exception_message;
	try
	{
		start_time = std::chrono::steady_clock::now();
		m_executor();
		end_time = std::chrono::steady_clock::now();
	}
	catch (std::exception const& e_error)
	{
		end_time = std::chrono::steady_clock::now();
		current_result.succeeded = false;
		// An exception occurred. Save the exception's message.
		current_result.failed_with_exception = true;
		exception_message = e_error.what();
		current_result.exception_message = to_const_string_view(exception_message);
	}
	catch (...)
	{
		end_time = std::chrono::steady_clock::now();
		current_result.succeeded = false;
		// An unknown exception occurred.
		current_result.failed_with_exception = true;
	}

	// Compute the amount of time that the test took to finish.
	current_result.duration_ns = std::chrono::duration_cast<std::chrono::nanoseconds>(end_time - start_time).count();

	t_runner.on_test_end(get_id(), current_result);

	detail_test::current_test.reset();
}

void test::load_owning_module(runner& t_runner)
{
	if (detail_test::state)
	{
		module* const current_module = detail_test::state->get_module(m_owning_module_id);
		if (current_module)
		{
			current_module->load(&t_runner);
		}
	}
}

}
