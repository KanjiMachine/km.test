//!
//! @file   state.cc
//! @author KanjiMachine
//! @brief  Unit tests system state.
//!

#include "state.h"

// C++
#include <filesystem>

// km.common
#include <km/string_view_utils.h>

#include "module.h"
#include "test.h"

namespace km::test::detail_test
{

_state::_state() :
	m_modules{},
	m_tests{},
	m_module_id_by_path{},
	m_test_id_by_name{}
{
}

_state::~_state()
{
	reset();
}

std::vector<module_id> _state::get_all_module_ids() const
{
	std::vector<module_id> result;

	result.reserve(m_modules.size());
	for (auto const& [ id, _ ] : m_modules)
	{
		result.push_back(id);
	}

	return result;
}

std::vector<test_id> _state::get_all_test_ids() const
{
	std::vector<test_id> result;

	result.reserve(m_tests.size());
	for (auto const& [ id, _ ] : m_tests)
	{
		result.push_back(id);
	}

	return result;
}

module* _state::get_module(module_id t_id) const
{
	if (!t_id.is_valid())
	{
		return nullptr;
	}

	auto const it = m_modules.find(t_id);
	if (it == m_modules.end())
	{
		return nullptr;
	}

	return it->second.get();
}

test* _state::get_test(test_id t_id) const
{
	if (!t_id.is_valid())
	{
		return nullptr;
	}

	auto const it = m_tests.find(t_id);
	if (it == m_tests.end())
	{
		return nullptr;
	}

	return it->second.get();
}

void _state::scan_directory(std::filesystem::path const& t_directory_path, scan_policy& t_scan_policy)
{
	std::error_code error_code;

	std::filesystem::directory_iterator const end;
	for (std::filesystem::directory_entry entry : std::filesystem::directory_iterator{ t_directory_path, std::filesystem::directory_options::follow_directory_symlink, error_code })
	{
		// @todo Maybe we can ignore some error codes.
		if (error_code)
		{
			return;
		}

		if (entry.is_directory())
		{
			// Directory.
			std::string const current_directory_path = std::filesystem::absolute(entry.path(), error_code).generic_string();
			if (error_code)
			{
				return;
			}

			// Check with the policy if we can visit the sub-directory.
			if (t_scan_policy.can_visit_directory(to_const_string_view(current_directory_path)))
			{
				// Load the modules in the sub-directory.
				scan_directory(entry.path(), t_scan_policy);
			}
		}
		else if (entry.is_regular_file())
		{
			// Potential module.
			std::string const absolute_module_path = std::filesystem::absolute(entry.path(), error_code).generic_string();
			if (error_code)
			{
				return;
			}

			// Check with the policy if we can load this module.
			if (t_scan_policy.can_load_module(to_const_string_view(absolute_module_path)))
			{
				// Attempt the scansion.
				scan_module(entry.path());
			}
		}
		// Otherwise skip the entry.
	}
}

module_id _state::scan_module(std::filesystem::path const& t_module_path)
{
	// Create a new module.
	std::error_code error_code;
	std::string const absolute_module_path = std::filesystem::absolute(t_module_path, error_code).string();
	if (error_code)
	{
		// Invalid parameters.
		return module_id::invalid();
	}

	// Check if this module has been already scanned.
	const auto it = m_module_id_by_path.find(absolute_module_path);
	if (it != m_module_id_by_path.end())
	{
		// module already scanned.
		return it->second;
	}

	auto new_module = std::make_unique<module>(to_const_string_view(absolute_module_path));
	module* const new_module_handle = new_module.get();

	module_id const moduleId = new_module->get_id();
	m_module_id_by_path.emplace(absolute_module_path, moduleId);
	m_modules.emplace(moduleId, std::move(new_module));

	// Load the module to register all its tests, then unload it immediately.
	new_module_handle->load();
	if (!new_module_handle->is_loaded())
	{
		// Failed to load the module. Remove it from the list.
		m_module_id_by_path.erase(absolute_module_path);
		m_modules.erase(moduleId);
		return module_id::invalid();
	}

	new_module_handle->unload();
	return moduleId;
}

test_id _state::register_test(const_string_view t_test_name, executor_callback t_executor)
{
	if (t_test_name.is_empty() || (t_executor == nullptr))
	{
		// Invalid parameters.
		return test_id::invalid();
	}

	module_id const current_module_id = module::get_current_id();
	if (!current_module_id.is_valid())
	{
		// Tests can be registered only when loading a test module.
		return test_id::invalid();
	}

	test* current_test = nullptr;
	std::string test_name = to_std_string(t_test_name);
	auto const it = m_test_id_by_name.find(test_name);
	if (it != m_test_id_by_name.end())
	{
		// A test with this name has been already registered.
		// Make sure it's the same test (same name and module).
		auto const tests_it = m_tests.find(it->second);
		if ((tests_it != m_tests.end()) && (tests_it->second->get_owning_module_id() == current_module_id))
		{
			current_test = tests_it->second.get();
		}
	}
	else
	{
		// Register a new test.
		auto pNewTest = std::make_unique<test>(t_test_name, current_module_id);
		current_test = pNewTest.get();

		test_id const current_test_id = pNewTest->get_id();
		m_test_id_by_name.emplace(std::move(test_name), current_test_id);
		m_tests.emplace(current_test_id, std::move(pNewTest));
	}

	if ((current_test == nullptr) || !current_test->update_executor(t_executor))
	{
		// Couldn't register the test (conflicting with an existing test).
		return test_id::invalid();
	}

	return current_test->get_id();
}

void _state::unregister_test(const_string_view t_test_name)
{
	if (t_test_name.is_empty())
	{
		// Invalid parameters.
		return;
	}

	module_id const current_module_id = module::get_current_id();
	if (!current_module_id.is_valid())
	{
		// Tests can be unregistered only when unloading a test module.
		return;
	}

	std::string const test_name = to_std_string(t_test_name);
	auto const it = m_test_id_by_name.find(test_name);
	if (it != m_test_id_by_name.end())
	{
		// Found a test with this name.
		// Make sure it's the same test (same name and module).
		auto const tests_it = m_tests.find(it->second);
		if ((tests_it != m_tests.end()) && (tests_it->second->get_owning_module_id() == current_module_id))
		{
			// Just clear the executor, don't remove the test so that it will be remembered.
			tests_it->second->clear_executor();
		}
	}
}

void _state::reset()
{
	m_test_id_by_name.clear();
	m_module_id_by_path.clear();
	m_tests.clear();
	m_modules.clear();
}

}
