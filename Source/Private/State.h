//!
//! @file   State.h
//! @author KanjiMachine
//! @brief  Unit tests system state.
//!

#pragma once

#include "RunnerFramework.h"

// C++
#include <cstddef>
#include <filesystem>
#include <memory>
#include <vector>

namespace km::test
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

	std::size_t GetModulesCount() const;
	Module const* GetModule(std::size_t t_index) const;

	int ScanDirectory(std::filesystem::path const& t_modulesPath, IModuleLoaderPolicy& t_policy);
	int ScanDirectory(std::filesystem::path const& t_directoryPath, std::filesystem::path const& t_modulesPath, IModuleLoaderPolicy& t_policy);

	void Reset();

private:
	std::vector<Module> m_modules;
};

inline std::unique_ptr<State> s_pState;
}
