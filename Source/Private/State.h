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
#include <cstddef>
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
class State
{
public:
	State();
	~State();

	std::vector<ModuleId> GetAllModuleIds() const;
	std::vector<TestId> GetAllTestIds() const;

	Module* GetModule(ModuleId t_id) const;
	Test* GetTest(TestId t_id) const;

	void ScanDirectory(std::filesystem::path const& t_directoryPath, IScanPolicy& t_scanPolicy);

	void ScanModule(std::filesystem::path const& t_modulePath);

	//! @brief Register a test.
	//! Test names must be unique; failing to do so will result in unexpected behavior (tests might fail to register or might be overridden).
	//! @param t_testName The name of the test to register.
	//! @param t_fnTestExecutor The executor function that the test will use.
	//! @return The ID of the registered test on success; an invalid ID otherwise.
	TestId RegisterTest(ConstStringView t_testName, FnExecutor t_fnTestExecutor);

	//! @brief Unregister a test.
	void UnregisterTest(ConstStringView t_testName);

	void Reset();

private:
	std::unordered_map<ModuleId, std::unique_ptr<Module>> m_modules;
	std::unordered_map<TestId, std::unique_ptr<Test>> m_tests;
	std::unordered_map<std::string, ModuleId> m_moduleIdByPath;
	std::unordered_map<std::string, TestId> m_testIdByName;
};

inline std::unique_ptr<State> s_pState;
}
