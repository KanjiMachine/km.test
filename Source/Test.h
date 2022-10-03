//!
//! @file   Test.h
//! @author KanjiMachine
//! @brief  Base class for unit tests.
//!

#pragma once

#include "LogDevice.h"

// KM.Common
#include <KM/TypeId.h>

// C++
#include <memory>
#include <string>
#include <vector>

namespace km::test
{
//! @brief Base class for unit tests.
class KM_TEST_API Test : public Logger
{
public:
  Test(ILogDevice* t_pLogDevice = nullptr);
  ~Test();

  //! @brief Run this test.
  //! @param t_szTestWorkingDir Path to a directory that tests can use to read/write files. If there are tests that requires some files, then those files should be placed in this directory.
  //! @param t_szFailureFileName Out parameter that will point to a string with the name of the source file where the test failed.
  //! @param t_failureLineNumber Out parameter that will contain the source line number where the test failed.
  //! @return true if the test succeeded, false otherwise. In case of failure, the two output parameters will be filled with details about where the failure occurred.
  bool Run(char const* t_szTestWorkingDir, char const*& t_szFailureFileName, int& t_failureLineNumber);

  //! @return The path to the working dir that tests can use for reading and writing files.
  char const* Dir() const;

  //! @brief Mark this test as failed.
  //! This method is called from Run() to signal to mark the failure of the test.
  //! Use KM_TEST_FAILED or KM_TEST_REQUIRED instead of calling this method directly, because those macros will supply the correct parameter values.
  //! @param t_szFileName The source file name where the test failed.
  //! @param t_lineNumber The source line number where the test failed.
  void Failure(char const* t_szFileName, int t_lineNumber);

  //! @return true if the test has failed, false otherwise.
  bool IsFailed() const;

protected:
  //! Virtual method re-implemented by concrete test classes. It executes the actual test.
  virtual void Run() = 0;

private:
  bool        m_isRunning;
  bool        m_isSuccessful;
  std::string m_testWorkingDir;
  char const* m_szFailureFileName;
  int         m_failureLineNumber;
};

//! @brief Test factory function signature.
using TestFactory = std::shared_ptr<Test>(*)(ILogDevice*);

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
  record.fnFactory = [](ILogDevice* t_pLogDevice) -> std::shared_ptr<Test> { return std::make_shared<TTest>(t_pLogDevice); };

  return Registration(std::move(record));
}
}
