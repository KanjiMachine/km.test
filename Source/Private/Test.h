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
//! @brief Class that describes a test.
//! Test IDs are tied to the object's identity, so this class is neither copyable nor movable.
class Test
{
public:
  Test(ConstStringView t_testName);
  Test(Test const&) = delete;
  Test(Test&&) = delete;

  TestId GetId() const noexcept;

  const std::string& GetName() const noexcept { return m_name; }

  void SetExecutor(FnExecutor t_fnExecutor) noexcept;

  void Run(ConstStringView t_workingDir, IRunner& t_runner);

  Test& operator=(Test const&) = delete;
  Test& operator=(Test&&) = delete;

private:
  //! @brief The name of the test.
  //! Tests must have an unique name.
  //! Empty names are not allowed.
  //! The character '/' allows to organize tests into categories and reduce the risk of colliding names.
  std::string m_name;
  //! @brief Function that executes the test.
  FnExecutor m_fnExecutor;
};
}
