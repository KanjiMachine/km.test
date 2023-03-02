//!
//! @file   State.cc
//! @author KanjiMachine
//! @brief  Unit tests system state.
//!

#include "State.h"

#include "Module.h"

// KM.Common
#include <KM/StringViewUtils.h>

// C++
#include <filesystem>

namespace km::test::detail_test
{
State::State() :
  m_modules{},
  m_moduleIdByPath{}
{
}

State::~State()
{
	Reset();
}

std::vector<ModuleId> State::GetAllModuleIds() const
{
  std::vector<ModuleId> result;

  result.reserve(m_modules.size());
  for (auto const& [ moduleId, pModule ] : m_modules)
  {
    result.push_back(moduleId);
  }

  return result;
}

Module* State::GetModule(ModuleId t_id) const
{
  auto const it = m_modules.find(t_id);
  if (it == m_modules.end())
  {
    return nullptr;
  }

  return it->second.get();
}

void State::ScanDirectory(std::filesystem::path const& t_directoryPath, IScanPolicy& t_scanPolicy)
{
  std::error_code errorCode;

  std::filesystem::directory_iterator const end;
  for (std::filesystem::directory_entry entry : std::filesystem::directory_iterator{ t_directoryPath, std::filesystem::directory_options::follow_directory_symlink, errorCode })
  {
    // @todo Maybe we can ignore some error codes.
    if (errorCode)
    {
      return;
    }

    if (entry.is_directory())
    {
      // Directory.
      std::string const directoryPath = std::filesystem::absolute(entry.path(), errorCode).generic_string();
      if (errorCode)
      {
        return;
      }

      // Check with the policy if we can visit the sub-directory.
      if (t_scanPolicy.CanVisitDirectory(toConstStringView(directoryPath)))
      {
        // Load the modules in the sub-directory.
        ScanDirectory(entry.path(), t_scanPolicy);
      }
    }
    else if (entry.is_regular_file())
    {
      // Potential module.
      std::string const absoluteModulePath = std::filesystem::absolute(entry.path(), errorCode).generic_string();
      if (errorCode)
      {
        return;
      }

      // Check with the policy if we can load this module.
      if (t_scanPolicy.CanLoadModule(toConstStringView(absoluteModulePath)))
      {
        // Attempt the scansion.
        ScanModule(entry.path());
      }
    }
    // Otherwise skip the entry.
  }
}

void State::ScanModule(std::filesystem::path const& t_modulePath)
{
  // Create a new module.
  std::error_code errorCode;
  std::string const absoluteModulePath = std::filesystem::absolute(t_modulePath, errorCode).string();
  if (errorCode)
  {
    return;
  }

  // Check if this module has been already scanned.
  const auto it = m_moduleIdByPath.find(absoluteModulePath);
  if (it != m_moduleIdByPath.end())
  {
    // Module already scanned.
    return;
  }

  auto pNewModule = std::make_unique<Module>(toConstStringView(absoluteModulePath));
  Module* const pModule = pNewModule.get();

  ModuleId const moduleId = pNewModule->GetId();
  m_moduleIdByPath.emplace(absoluteModulePath, moduleId);
  m_modules.emplace(moduleId, std::move(pNewModule));

  pModule->Load();
  if (!pModule->IsLoaded())
  {
    // Failed to load the module. Remove it from the list.
    m_moduleIdByPath.erase(absoluteModulePath);
    m_modules.erase(moduleId);
  }
}

void State::Reset()
{
  m_moduleIdByPath.clear();
  m_modules.clear();
}
}
