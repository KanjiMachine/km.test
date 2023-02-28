//!
//! @file   KM/Test/IScanPolicy.h
//! @author KanjiMachine
//! @brief  Unit test module scanning policy.
//!

#pragma once

// KM.Common
#include <KM/StringView.h>

namespace km::test
{
//! @brief Interface for controlling what modules will be loaded by module scanning functions.
struct IScanPolicy
{
  virtual ~IScanPolicy() {}

  //! @brief Determine whether the given module should be loaded or not.
  //! @param t_modulePath Absolute path to the module file to load.
  //! @return true if the module should be loaded, false otherwise.
  virtual bool CanLoadModule(ConstStringView t_modulePath) = 0;

  //! @brief Determine whether the given directory should be visited or not.
  //! @param t_directoryPath Absolute path to the directory.
  //! @return true if the directory should be visited, false otherwise.
  virtual bool CanVisitDirectory(ConstStringView t_directoryPath) = 0;
};

//! @brief Namespace containing scan policies provided by the library.
namespace scan_policies
{
//! @brief Scan policy that loads all the modules in a directory, recursively.
class KM_TEST_API LoadAll : public IScanPolicy
{
public:
  // IModuleLoaderPolicy
  virtual bool CanLoadModule(ConstStringView /*t_modulePath*/) override { return true; }
  virtual bool CanVisitDirectory(ConstStringView /*t_directoryPath*/) override { return true; }
  // ~IModuleLoaderPolicy
};

//! @brief Scan policy that loads all the modules in a directory without recursing into sub-directories.
class KM_TEST_API LoadNonRecursive : public IScanPolicy
{
public:
  // IModuleLoaderPolicy
  virtual bool CanLoadModule(ConstStringView /*t_modulePath*/) override { return true; }
  virtual bool CanVisitDirectory(ConstStringView /*t_directoryPath*/) override { return true; }
  // ~IModuleLoaderPolicy
};
}
}
