//!
//! @file   Test.h
//! @author KanjiMachine
//! @brief  Base class for unit tests.
//!

#pragma once

// KM.Common
#include <KM/TypeId.h>

// C++
#include <cstdarg>
#include <memory>
#include <string>
#include <string_view>
#include <vector>

namespace km::test
{
class LoggerEntry;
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

//! @brief RAII object for indenting log messages during a test.
class KM_TEST_API LogIndent
{
public:
  explicit LogIndent(std::size_t t_indentLevel = 1);
  ~LogIndent();

private:
  std::size_t m_indentLevel;
};

//! @brief Log a message inside a test.
//! @return A log entry.
KM_TEST_API LoggerEntry log();

//! @brief Log a message inside a test.
//! @param t_szFormatMessage The message as a format string.
//! @param ... The format arguments.
KM_TEST_API void log(char const* t_szFormatMessage, ...);

//! @brief Log a message inside a test.
//! @param t_szFormatMessage The message as a format string.
//! @param t_formatArgs The format arguments.
KM_TEST_API void logv(char const* t_szFormatMessage, std::va_list t_formatArgs);

//! @return The path to the working dir that tests can use for reading and writing files.
KM_TEST_API std::string_view dir();

//! @brief Mark the current test as failed.
//! Use KM_TEST_FAILED or KM_TEST_REQUIRED instead of calling this method directly, because those macros will supply the correct parameter values.
//! @param t_szFileName The source file name where the test failed.
//! @param t_lineNumber The source line number where the test failed.
KM_TEST_API void failure(std::string_view t_fileName, int t_lineNumber);

//! @return true if the test has failed, false otherwise.
KM_TEST_API bool isFailed();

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

//! @brief Class representing a test registration.
//! It takes care of adding/removing the test to/from the test list.
class KM_TEST_API Registration
{
public:
  template<typename TTest>
  static Registration Create(std::string_view t_testName);

  ~Registration();

private:
  explicit Registration(Record&& t_records);

private:
  //! @brief The registered test's name. If it's empty, then the test registration has failed.
  std::string m_testName;
};

template<typename TTest>
inline Registration Registration::Create(std::string_view t_testName)
{
  Record record;
  record.name = t_testName;
  record.fnFactory = [](std::string_view t_workingDir, ILogDevice* t_pLogDevice) -> std::shared_ptr<Test> { return std::make_shared<TTest>(t_workingDir, t_pLogDevice); };

  return Registration(std::move(record));
}
}
