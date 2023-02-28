//!
//! @file   State.cc
//! @author KanjiMachine
//! @brief  Unit tests system state.
//!

#include "State.h"

#include "Module.h"

// C++
#include <filesystem>

namespace km::test::detail_test
{
State::State()
{
}

State::~State()
{
	Reset();
}

std::size_t State::GetModulesCount() const
{
  return m_modules.size();
}

Module const* State::GetModule(std::size_t t_index) const
{
  if (t_index < m_modules.size())
  {
    return &m_modules[t_index];
  }

  return nullptr;
}

int State::ScanDirectory(std::filesystem::path const& t_modulesPath, IModuleLoaderPolicy& t_policy)
{
  return ScanDirectory(t_modulesPath, t_modulesPath, t_policy);
}

int State::ScanDirectory(std::filesystem::path const& t_directoryPath, std::filesystem::path const& t_modulesPath, IModuleLoaderPolicy& t_policy)
{
  std::error_code errorCode;
  int modulesLoaded = 0;

  std::filesystem::directory_iterator const end;
  for (std::filesystem::directory_entry entry : std::filesystem::directory_iterator{ t_directoryPath, std::filesystem::directory_options::follow_directory_symlink, errorCode })
  {
    // @todo Maybe we can ignore some error codes.
    if (errorCode)
    {
      return -1;
    }

    if (entry.is_directory())
    {
      // Directory.
      std::string const directoryPath = std::filesystem::relative(entry.path(), t_modulesPath, errorCode).generic_string();
      if (errorCode)
      {
        return -1;
      }

      // Check with the policy if we can visit the sub-directory.
      if (t_policy.CanVisitSubDirectory(directoryPath))
      {
        // Load the modules in the sub-directory.
        int const newModulesCount = ScanDirectory(entry.path(), t_modulesPath, t_policy);
        if (newModulesCount >= 0)
        {
          // No errors occurred; include the loaded modules in the total count.
          modulesLoaded += newModulesCount;
        }
      }
    }
    else if (entry.is_regular_file())
    {
      // Potential module.
      std::string const absoluteModulePath = std::filesystem::absolute(entry.path(), errorCode).generic_string();
      if (errorCode)
      {
        return -1;
      }

      // Check whether this module has been already loaded.
      if (std::find_if(m_modules.cbegin(), m_modules.cend(), [&absoluteModulePath](Module const& t_module) { return t_module.GetPath() == absoluteModulePath; }) == m_modules.cend())
      {
        std::string const modulePath = std::filesystem::relative(entry.path(), t_modulesPath, errorCode).generic_string();
        if (errorCode)
        {
          return -1;
        }

        // Check with the policy if we can load this module.
        if (t_policy.CanLoadModule(modulePath))
        {
          // Try loading the potential module.
          Module testModule(absoluteModulePath);
          if (testModule.IsValid())
          {
            // The file is a valid module and it has been loaded.
            m_modules.push_back(std::move(testModule));
            ++modulesLoaded;
          }
        }
      }
    }
    // Otherwise skip the entry.
  }

  return modulesLoaded;
}

void State::Reset()
{
  m_modules.clear();
}
}
