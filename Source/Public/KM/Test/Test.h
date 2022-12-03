//!
//! @file   KM/Test/Test.h
//! @author KanjiMachine
//! @brief  Base class for unit tests.
//!

#pragma once

// C++
#include <cstdint>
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
  //! @brief Whether the test was successful or not.
  bool isSuccessful = false;
  //! @brief In case of failure, whether the test failed with an unhandled exception or not.
  bool failedWithException = false;
  //! @brief In case of failure, it contains the name of the file where the test failed; otherwise its value is unspecified.
  std::string_view failureFileName;
  //! @brief In case of failure, it contains the line number of the file where the test failed; otherwise its value is unspecified.
  int failureLineNumber = -1;
  //! @brief In case of failure with unhandled exception, it contains the message embedded in the exception object.
  //! The message is provided only if the exception is based on std::exception.
  std::string exceptionMessage;
  //! @brief The amount of time that the test took to complete the execution, in nanoseconds.
  std::uint_least64_t durationNs = 0;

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
  Result Run() noexcept;

protected:
  //! Virtual method re-implemented by concrete test classes. It executes the actual test.
  virtual void Execute() = 0;

private:
  Private* m_pPrivate;
};

//! @brief Struct that stores a test definition.
struct Record
{
  //! @brief Signature of the run test function.
  using FnRunTest = Result(*)(std::string_view, ILogDevice*);

  //! @brief The name of the test.
  //! Tests must have an unique name.
  //! Empty names are not allowed.
  //! The character '/' allows to organize tests into categories and reduce the risk of colliding names.
  std::string name;
  //! @brief Function that executes the test.
  FnRunTest fnRun;
};
}
