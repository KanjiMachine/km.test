//!
//! @file   KM/Test/System.h
//! @author KanjiMachine
//! @brief  Unit tests system and API for runners.
//!

#pragma once

#include "IScanPolicy.h"
#include "RunnerFramework.h"

// KM.Common
#include <KM/Id.h>
#include <KM/StringView.h>

// C++
#include <vector>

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

enum class EId
{
	Module
};

//! @brief ID type for test module objects managed by the library.
using ModuleId = Id<EId, EId::Module>;

//! @brief Get the list of scanned test modules.
//! @return A vector containing the IDs of the scanned modules.
KM_TEST_API std::vector<ModuleId> getModules();

//! @brief Get the absolute path of a test module.
//! @param t_id The module ID.
//! @return The absolute path of the test module on success; an empty string otherwise.
KM_TEST_API ConstStringView getModulePath(ModuleId t_id);

//! @brief Scan the given directory for test modules.
//! @param t_directoryPath Path to the directory to scan.
//! @param t_scanPolicy The scan policy to use.
KM_TEST_API void scanDirectory(ConstStringView t_directory, IScanPolicy& t_scanPolicy);

//! @brief Scan the given directory for test modules.
//! This overload passes a default-constructed scan policy object to scanDirectory(ConstStringView, IScanPolicy&).
//! @tparam TScanPolicy The scan policy class to use.
//! @param t_directoryPath Path to the directory to scan.
template<typename TScanPolicy = scan_policies::LoadAll, typename = std::enable_if_t<std::is_default_constructible_v<TScanPolicy>>>
void scanDirectory(ConstStringView t_directory);

//! @brief Unload all the loaded test modules.
KM_TEST_API void reset();
}

#include "System.inl"
