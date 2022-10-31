//!
//! @file   KM/Test/RunnerFramework.h
//! @author KanjiMachine
//! @brief  Unit test runner framework.
//!

#pragma once

#include "ILogDevice.h"
#include "Test.h"

// KM.Common
#include <KM/Span.h>

// C++
#include <cstddef>
#include <string_view>

namespace km::test
{
struct IModuleLoaderPolicy;
}

namespace km::test
{
//! @brief Get all the available tests.
//! @return A span of test records.
KM_TEST_API Span<Record const> getAllTests();

//! @brief Dynamically load the test modules located in the given directory.
//! The directory will be scanned and the found modules will be loaded using the host platform's dynamic linking facility.
//! @param t_modulesDirectoryPath Path to the directory containing the modules to load. Relative directories will be interpreted relative to the current working directory.
//! @param t_policy Policy instance used to determine which modules to load.
//! @return The amount of modules loaded, or -1 in case of error.
//! @note Loading test modules might cause dependent modules to be loaded as well.
//!       Also remember that loading arbitrary modules might result in loading malicious code; you can control which modules
//!       to load through the module loader policy.
KM_TEST_API int loadTestModules(std::string_view t_modulesDirectoryPath, IModuleLoaderPolicy& t_policy);
inline int loadTestModules(std::string_view t_modulesDirectoryPath, IModuleLoaderPolicy&& t_policy) { return loadTestModules(t_modulesDirectoryPath, t_policy); }

//! @brief Unload all the test modules loaded dynamically via loadTestModules().
//! This method can be used to free the resources associated to test modules when they're not necessary anymore.
KM_TEST_API void unloadAllTestModules();

//! @return The amount of test modules currently loaded.
KM_TEST_API std::size_t getLoadedTestModulesCount() noexcept;

//! @brief Get the full path of a loaded test module.
//! @param t_index The index of the test module.
//! @return The full path of the loaded test module at t_index on success; an empty string otherwise.
KM_TEST_API std::string_view getLoadedTestModulePath(std::size_t t_index) noexcept;

//! @brief Interface for controlling what modules will be loaded by loadTestModules().
struct IModuleLoaderPolicy
{
  virtual ~IModuleLoaderPolicy() {}

  //! @brief Determine whether the given module should be loaded or not.
  //! @param t_moduleFilePath Path to the module file to load. The path is relative to the modules directory path passed to loadTestModules().
  //! @return true if the module should be loaded, false otherwise.
  virtual bool CanLoadModule(std::string_view t_moduleFilePath) = 0;

  //! @brief Determine whether the given sub-directory should be visited or not.
  //! @param t_subDirectoryPath Path to the sub-directory. The path is relative to the modules directory path passed to loadTestModules().
  //! @return true if the sub-directory should be visitied, false otherwise.
  virtual bool CanVisitSubDirectory(std::string_view t_subDirectoryPath) = 0;
};

//! @brief Namespace containing some default module loader policies that can be used with loadTestModules().
namespace module_loader_policies
{
//! @brief Module loader policy that loads all the modules in the directory excluding sub-directories.
class KM_TEST_API LoadAll : public IModuleLoaderPolicy
{
public:
  // IModuleLoaderPolicy
  virtual bool CanLoadModule(std::string_view /*t_moduleFilePath*/) override { return true; }
  virtual bool CanVisitSubDirectory(std::string_view /*t_subDirectoryPath*/) override { return false; }
  // ~IModuleLoaderPolicy
};

//! @brief Module loader policy that loads all the modules in the directory including sub-directories.
class KM_TEST_API LoadAllRecursive : public IModuleLoaderPolicy
{
public:
  // IModuleLoaderPolicy
  virtual bool CanLoadModule(std::string_view /*t_moduleFilePath*/) override { return true; }
  virtual bool CanVisitSubDirectory(std::string_view /*t_subDirectoryPath*/) override { return true; }
  // ~IModuleLoaderPolicy
};
}
}
