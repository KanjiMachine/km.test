//!
//! @file   State.h
//! @author KanjiMachine
//! @brief  Unit tests system state.
//!

#pragma once

#include "IScanPolicy.h"
#include "Registration.h"
#include "System.h"

// C++
#include <filesystem>
#include <memory>
#include <string>
#include <unordered_map>
#include <vector>

namespace km::test::detail_test
{
class Module;
class Test;
}

namespace km::test::detail_test
{
//! @brief Class that encapsulates the entire state of the library.
class State
{
public:
	State();
	~State();

	//! @brief Get the IDs of all the scanned modules.
	//! @return A vector containing the IDs of all the scanned modules.
	std::vector<ModuleId> GetAllModuleIds() const;

	//! @brief Get the IDs of all the registered tests.
	//! @return A vector containing the IDs of all the registered tests.
	std::vector<TestId> GetAllTestIds() const;

	//! @brief Get a module from its ID.
	//! @param t_id The module ID.
	//! @return A pointer to the corresponding module object on success; nullptr otherwise.
	Module* GetModule(ModuleId t_id) const;

	//! @brief Get a test from its ID.
	//! @param t_id The test ID.
	//! @return A pointer to the corresponding test object on success; nullptr otherwise.
	Test* GetTest(TestId t_id) const;

	//! @brief Scan a directory for test modules.
	//! @param t_directorypath Path to the directory to scan.
	//! @param t_scanPolicy The scan policy to use.
	void ScanDirectory(std::filesystem::path const& t_directoryPath, IScanPolicy& t_scanPolicy);

	//! @brief Scan a module for tests.
	//! @param t_modulePath Path to the module to scan.
	//! @return The ID of the scanned module on success; an invalid ID otherwise.
	ModuleId ScanModule(std::filesystem::path const& t_modulePath);

	//! @brief Register a test.
	//! Test names must be unique; failing to do so will result in unexpected behavior (tests might fail to register or might be overridden).
	//! Tests can be registered only while a test module is being loaded.
	//! @param t_testName The name of the test to register.
	//! @param t_fnTestExecutor The executor function that the test will use.
	//! @return The ID of the registered test on success; an invalid ID otherwise.
	TestId RegisterTest(ConstStringView t_testName, FnExecutor t_fnTestExecutor);

	//! @brief Unregister a test.
	//! Tests can be registered only while a test module is being unloaded.
	void UnregisterTest(ConstStringView t_testName);

	//! @brief Reset the state, clearing the info about all the tests and modules.
	void Reset();

private:
	std::unordered_map<ModuleId, std::unique_ptr<Module>> m_modules;
	std::unordered_map<TestId, std::unique_ptr<Test>> m_tests;
	std::unordered_map<std::string, ModuleId> m_moduleIdByPath;
	std::unordered_map<std::string, TestId> m_testIdByName;
};

//! @brief The global library state.
inline std::unique_ptr<State> s_pState;
}
