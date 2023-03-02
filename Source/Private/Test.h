//!
//! @file   Test.h
//! @author KanjiMachine
//! @brief  Unit test object.
//!

#pragma once

#include "Registration.h"
#include "System.h"

// KM.Common
#include <KM/StringView.h>

// C++
#include <cstdint>
#include <memory>
#include <string>

namespace km::test
{
struct ILogDevice;
}

namespace km::test::detail_test
{
//! @brief Class that describes and executes a test.
//! Test IDs are tied to the object's identity, so this class is neither copyable nor movable.
class Test
{
public:
  Test(ConstStringView t_testName, ModuleId t_owningModuleId);
  Test(Test const&) = delete;
  Test(Test&&) = delete;

  //! @brief Get the ID of this test.
  //! @return The ID of this test.
  TestId GetId() const noexcept;

  //! @brief Get the name of this test.
  //! @return The name of this test.
  const std::string& GetName() const noexcept { return m_name; }

  //! @brief Get the ID of the module that owns this test.
  //! @return The ID of the module that owns this test.
  ModuleId GetOwningModuleId() const noexcept { return m_owningModuleId; }

  //! @brief Update the executor function for this test.
  //! Once set, an executor function cannot be changed until ClearExecutor() is called.
  //! @param t_fnExecutor The new executor function.
  //! @return true if the executor function was updated successfully; false otherwise.
  bool UpdateExecutor(FnExecutor t_fnExecutor) noexcept;

  //! @brief Clear the executor function set on this test.
  //! This function is called when the module that owns the test is unloaded, causing the executor function to not be available anymore.
  void ClearExecutor() noexcept;

  //! @brief Run this test.
  //! The module that owns this test will be loaded automatically if necessary.
  //! @param t_workingDir The working directory for the test.
  //! @param t_runner The runner that handles the test.
  void Run(ConstStringView t_workingDir, IRunner& t_runner);

  Test& operator=(Test const&) = delete;
  Test& operator=(Test&&) = delete;

private:
  //! @brief Load the module that owns this test, if not already loaded.
  //! Loading the module ensures that the executor function is properly set.
  //! @param t_runner The runner that handles the test.
  void LoadOwningModule(IRunner& t_runner);

private:
  //! @brief The name of the test.
  //! Tests must have an unique name.
  //! Empty names are not allowed.
  //! The character '/' allows to organize tests into categories and reduce the risk of colliding names.
  std::string m_name;
  //! @brief The ID of the module that owns this test.
  ModuleId m_owningModuleId;
  //! @brief Function that executes the test.
  FnExecutor m_fnExecutor;
};
}
