//!
//! @file   RunnerFramework.cc
//! @author KanjiMachine
//! @brief  Unit test runner framework.
//!

#include "RunnerFramework.h"

#include "FrameworkPrivate.h"
#include "Module.h"

// KM.Common
#include <KM/SpanUtils.h>

// C++
#include <algorithm>
#include <filesystem>
#include <string>
#include <utility>
#include <vector>

namespace km::test
{
namespace detail
{
std::vector<Module>& getLoadedModules()
{
  static std::vector<Module> s_modules;
  return s_modules;
}

int loadTestModulesInternal(std::filesystem::path const& t_modulesPath, std::filesystem::path const& t_currentPath, IModuleLoaderPolicy& t_policy)
{
  std::error_code errorCode;
  int modulesLoaded = 0;

  std::filesystem::directory_iterator const end;
  for (std::filesystem::directory_iterator it{ t_currentPath, std::filesystem::directory_options::follow_directory_symlink, errorCode }; it != end; ++it)
  {
    // @todo Maybe we can ignore some error codes.
    if (errorCode)
    {
      return -1;
    }

    if (it->is_directory())
    {
      // Directory.
      std::string const directoryPath = std::filesystem::relative(it->path(), t_modulesPath, errorCode).generic_string();
      if (errorCode)
      {
        return -1;
      }

      // Check with the policy if we can visit the sub-directory.
      if (t_policy.CanVisitSubDirectory(directoryPath))
      {
        // Load the modules in the sub-directory.
        modulesLoaded += loadTestModulesInternal(t_modulesPath, it->path(), t_policy);
      }
    }
    else if (it->is_regular_file())
    {
      // Potential module.
      std::string const absoluteModulePath = std::filesystem::absolute(it->path(), errorCode).generic_string();
      if (errorCode)
      {
        return -1;
      }

      // Check whether this module has been already loaded.
      std::vector<Module>& loadedModules = getLoadedModules();
      if (std::find_if(loadedModules.cbegin(), loadedModules.cend(), [&absoluteModulePath](Module const& t_module) { return t_module.GetPath() == absoluteModulePath; }) == loadedModules.cend())
      {
        std::string const modulePath = std::filesystem::relative(it->path(), t_modulesPath, errorCode).generic_string();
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
            loadedModules.push_back(std::move(testModule));
            ++modulesLoaded;
          }
        }
      }
    }
    // Otherwise skip the entry.
  }

  return modulesLoaded;
}
}

Span<Record const> getAllTests()
{
  return ToSpan(detail::getTests());
}

int loadTestModules(std::string_view t_modulesDirectoryPath, IModuleLoaderPolicy& t_policy)
{
  std::filesystem::path const modulesPath{ t_modulesDirectoryPath };
  return detail::loadTestModulesInternal(modulesPath, modulesPath, t_policy);
}

void unloadAllTestModules()
{
  // Destroying a Module object automatically unloads it.
  detail::getLoadedModules().clear();
}

std::size_t getLoadedTestModulesCount() noexcept
{
  return detail::getLoadedModules().size();
}

std::string_view getLoadedTestModulePath(std::size_t t_index) noexcept
{
  std::vector<Module> const& modules = detail::getLoadedModules();
  if (t_index < modules.size())
  {
    return modules[t_index].GetPath();
  }

  return {};
}
}
