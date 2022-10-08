//!
//! @file   Test.h
//! @author KanjiMachine
//! @brief  Base class for unit tests.
//!

#pragma once

// C++
#include <memory>
#include <string>
#include <string_view>

namespace km::test
{
struct ILogDevice;
}

namespace km::test
{
//! @brief Struct storing the result of a test run.
struct Result
{
  bool             isSuccessful = false;
  std::string_view failureFileName;
  int              failureLineNumber = -1;

  explicit operator bool() const { return isSuccessful; }
};

//! @brief Base class for unit tests.
class KM_TEST_API Test
{
public:
  struct Private;

public:
  Test(std::string_view t_workingDir = {}, ILogDevice* t_pLogDevice = nullptr);
  ~Test();

  //! @brief Run this test.
  //! @return The test's result.
  Result Run();

protected:
  //! Virtual method re-implemented by concrete test classes. It executes the actual test.
  virtual void Execute() = 0;

private:
  Private* m_pPrivate;
};

//! @brief Test factory function signature.
using TestFactory = std::shared_ptr<Test>(*)(std::string_view, ILogDevice*);

//! @brief Struct that stores a test definition.
struct Record
{
  //! @brief The name of the test.
  //! Tests must have an unique name.
  //! Empty names are not allowed.
  //! The character '/' allows to organize tests into categories and reduce the risk of colliding names.
  std::string name;
  //! @brief Function that creates instances of the test class.
  TestFactory fnFactory;
};
}
