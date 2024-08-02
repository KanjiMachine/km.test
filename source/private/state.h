//!
//! \file   state.h
//! \author KanjiMachine
//! \brief  Unit tests system state.
//!

#pragma once

// C++
#include <filesystem>
#include <memory>
#include <string>
#include <unordered_map>
#include <vector>

#include "scan_policy.h"
#include "registration.h"
#include "system.h"

namespace km::test::detail_test
{
class module;
class test;
}

namespace km::test::detail_test
{

//! \brief Class that encapsulates the entire state of the library.
class _state
{
public:
	_state();
	~_state();

	//! \brief Get the IDs of all the scanned modules.
	//! \return A vector containing the IDs of all the scanned modules.
	std::vector<module_id> get_all_module_ids() const;

	//! \brief Get the IDs of all the registered tests.
	//! \return A vector containing the IDs of all the registered tests.
	std::vector<test_id> get_all_test_ids() const;

	//! \brief Get a module from its ID.
	//! \param t_id The module ID.
	//! \return A pointer to the corresponding module object on success; nullptr otherwise.
	module* get_module(module_id t_id) const;

	//! \brief Get a test from its ID.
	//! \param t_id The test ID.
	//! \return A pointer to the corresponding test object on success; nullptr otherwise.
	test* get_test(test_id t_id) const;

	//! \brief Scan a directory for test modules.
	//! \param t_directorypath Path to the directory to scan.
	//! \param t_scan_policy The scan policy to use.
	void scan_directory(std::filesystem::path const& t_directory_path, scan_policy& t_scan_policy);

	//! \brief Scan a module for tests.
	//! \param t_module_path Path to the module to scan.
	//! \return The ID of the scanned module on success; an invalid ID otherwise.
	module_id scan_module(std::filesystem::path const& t_module_path);

	//! \brief Register a test.
	//! \details Test names must be unique; failing to do so will result in unexpected behavior (tests might fail to register or might be overridden).
	//! Tests can be registered only while a test module is being loaded.
	//! \param t_test_name The name of the test to register.
	//! \param t_executor The executor function that the test will use.
	//! \return The ID of the registered test on success; an invalid ID otherwise.
	test_id register_test(const_string_view t_test_name, executor_callback t_executor);

	//! \brief Unregister a test.
	//! \details Tests can be registered only while a test module is being unloaded.
	void unregister_test(const_string_view t_test_name);

	//! \brief Reset the state, clearing the info about all the tests and modules.
	void reset();

private:
	std::unordered_map<module_id, std::unique_ptr<module>> m_modules;
	std::unordered_map<test_id, std::unique_ptr<test>> m_tests;
	std::unordered_map<std::string, module_id> m_module_id_by_path;
	std::unordered_map<std::string, test_id> m_test_id_by_name;
};

//! \brief The global library state.
inline std::unique_ptr<_state> state;

}
