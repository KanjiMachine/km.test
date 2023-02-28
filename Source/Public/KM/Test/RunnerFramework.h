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
KM_TEST_API Span<Test const> getAllTests();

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
