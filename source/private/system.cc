//!
//! @file   system.cc
//! @author KanjiMachine
//! @brief  Unit tests system and API for runners.
//!

#include "system.h"

// C++
#include <filesystem>

// km.common
#include <km/string_view_utils.h>

#include "module.h"
#include "state.h"
#include "test.h"

namespace km::test
{

system::system() :
	m_state{}
{
	if (detail_test::state == nullptr)
	{
		detail_test::state = std::make_unique<detail_test::_state>();
		m_state = detail_test::state.get();
	}
}

system::~system()
{
	if (detail_test::state.get() == m_state)
	{
		detail_test::state.reset();
	}
}

namespace detail_test
{

//! @brief Unload a test module.
//! @param t_id The ID of the module to unload.
//! @param t_runner The runner handling the tests.
static void unload_module(module_id t_id, runner& t_runner)
{
	detail_test::module* const current_module = detail_test::state->get_module(t_id);
	if (current_module)
	{
		current_module->unload(&t_runner);
	}
}

}

void run_tests(span<test_id const> t_tests, const_string_view t_work_directory, runner& t_runner)
{
	if (detail_test::state == nullptr)
	{
		return;
	}

	module_id previous_test_module_id;
	for (test_id current_test_id : t_tests)
	{
		detail_test::test* const current_test = detail_test::state->get_test(current_test_id);
		if (current_test)
		{
			module_id const test_module_id = current_test->get_owning_module_id();
			if (previous_test_module_id != test_module_id)
			{
				// The current test comes from a different module.
				// Unload the previous test's module first.
				detail_test::unload_module(previous_test_module_id, t_runner);
				previous_test_module_id = test_module_id;
			}
			current_test->run(t_work_directory, t_runner);
		}
		else
		{
			t_runner.on_invalid_test_id(current_test_id);
		}
	}

	// Unload the module of the last executed test.
	detail_test::unload_module(previous_test_module_id, t_runner);
}

module_id scan_module(const_string_view t_module_path)
{
	if (detail_test::state)
	{
		std::filesystem::path const module_path{ t_module_path.begin(), t_module_path.end() };
		return detail_test::state->scan_module(module_path);
	}

	return module_id::invalid();
}

void scan_directory(const_string_view t_directory_path, scan_policy& t_scan_policy)
{
	if (detail_test::state)
	{
		std::filesystem::path const directory_path{ t_directory_path.begin(), t_directory_path.end() };
		detail_test::state->scan_directory(directory_path, t_scan_policy);
	}
}

std::vector<module_id> get_modules()
{
	if (detail_test::state)
	{
		return detail_test::state->get_all_module_ids();
	}

	return {};
}

std::vector<test_id> get_tests()
{
	if (detail_test::state)
	{
		return detail_test::state->get_all_test_ids();
	}

	return {};
}

const_string_view get_module_path(module_id t_id)
{
	if (detail_test::state)
	{
		detail_test::module const* const current_module = detail_test::state->get_module(t_id);
		if (current_module)
		{
			return current_module->get_path();
		}
	}

	return {};
}

const_string_view get_test_name(test_id t_id)
{
	if (detail_test::state)
	{
		detail_test::test const* const current_test = detail_test::state->get_test(t_id);
		if (current_test)
		{
			return to_const_string_view(current_test->get_name());
		}
	}

	return {};
}

void reset()
{
	if (detail_test::state)
	{
		detail_test::state->reset();
	}
}

}
