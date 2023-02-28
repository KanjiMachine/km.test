//!
//! @file   KM/Test/System.h
//! @author KanjiMachine
//! @brief  Unit tests system and API for runners.
//!

#pragma once

#include "RunnerFramework.h"

// KM.Common
#include <KM/StringView.h>

namespace km::test
{
class KM_TEST_API System
{
public:
	System();
	~System();

private:
	void* m_pState;
};

//! @brief Get the number of loaded test modules.
//! @return The number of loaded test modules.
KM_TEST_API std::size_t getModulesCount();

//! @brief Get the absolute path of a test module.
//! @param t_index The test module index.
//! @return The absolute path of the test module on success; an empty string otherwise.
KM_TEST_API ConstStringView getModulePath(std::size_t t_moduleIndex);

//! @brief Scan the given directory for test modules.
//! @param t_directoryPath Path to the directory to scan.
//! @param t_scanPolicy The scan policy to use.
KM_TEST_API int scanDirectory(ConstStringView t_directory, IModuleLoaderPolicy& t_policy);

//! @brief Scan the given directory for test modules.
//! This overload creates a policy object on the fly and passes it to scanDirectory(ConstStringView, IModuleLoaderPolicy&).
//! @tparam TPolicy The scan policy class to use.
//! @param t_directoryPath Path to the directory to scan.
template<typename TPolicy = module_loader_policies::LoadAll, typename = std::enable_if_t<std::is_default_constructible_v<TPolicy>>>
int scanDirectory(ConstStringView t_directory);

//! @brief Unload all the loaded test modules.
KM_TEST_API void reset();
}

#include "System.inl"
