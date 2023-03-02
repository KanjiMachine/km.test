//!
//! @file   State.h
//! @author KanjiMachine
//! @brief  Unit tests system state.
//!

#pragma once

#include "IScanPolicy.h"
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
}

namespace km::test::detail_test
{
class State
{
public:
	State();
	~State();

	std::vector<ModuleId> GetAllModuleIds() const;

	Module* GetModule(ModuleId t_id) const;

	void ScanDirectory(std::filesystem::path const& t_directoryPath, IScanPolicy& t_scanPolicy);

	void ScanModule(std::filesystem::path const& t_modulePath);

	void Reset();

private:
	std::unordered_map<ModuleId, std::unique_ptr<Module>> m_modules;
	std::unordered_map<std::string, ModuleId> m_moduleIdByPath;
};

inline std::unique_ptr<State> s_pState;
}
