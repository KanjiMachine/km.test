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

#define KM_TEST_ID(prefix, number) KM_TEST_ID_(prefix, number)
#define KM_TEST_ID_(prefix, number) prefix ## number
#define KM_TEST_(testNumber, testName) \
  namespace \
  {\
  class KM_TEST_ID(Test_, testNumber) : public ::km::test::Test \
  { \
  public: \
    using Test::Test; \
  protected: \
    virtual void Run() override; \
  }; \
  ::km::test::Registration KM_TEST_ID(s_testRegistration_, testNumber) = ::km::test::Registration::Create<KM_TEST_ID(Test_, testNumber)>(testName); \
  } \
  void KM_TEST_ID(Test_, testNumber)::Run()

//! Define a new test.
//! @param testName The name of this test. Tests can be organized into (nested) categories by separating them with the character '/'.
#define KM_TEST(testName) KM_TEST_(__COUNTER__, testName)

//! Define a new typed test. Typed test must then be instanced with a specific type in order to be actually executed.
//! @param testName The name of this test. Tests can be organized into (nested) categories by separating them with the character '/'.
#define KM_TYPED_TEST(typedTestId, testName) \
  namespace \
  {\
  template<typename TTypeArgument> \
  class TypedTest_##typedTestId : public ::km::test::Test \
  { \
  public: \
    using Test::Test; \
    static constexpr char s_szName[] = testName; \
  protected: \
    virtual void Run() override; \
  }; \
  } \
  template<typename TTypeArgument> \
  void TypedTest_##typedTestId<TTypeArgument>::Run()

#define KM_TYPED_TEST_INSTANCE_(testNumber, typedTestId, type, typeName) \
  namespace { \
  ::km::test::Registration KM_TEST_ID(s_testRegistration_, testNumber) = ::km::test::Registration::Create<TypedTest_##typedTestId<type>>(std::string(TypedTest_##typedTestId<type>::s_szName) + " [with type = " + typeName + "]"); \
  }

#define KM_TYPED_TEST_INSTANCE(typedTestId, type) KM_TYPED_TEST_INSTANCE_(__COUNTER__, typedTestId, type, #type)

#define THIS_TEST (*this)

#define THIS_TYPE TTypeArgument

#define KM_TEST_FAILED_EX(test) \
  do \
  { \
    (test).Failure(__FILE__, __LINE__); \
    return; \
  } \
  while (false)

#define KM_TEST_FAILED KM_TEST_FAILED_EX(THIS_TEST)

#define KM_TEST_REQUIRED_EX(test, check) \
  do \
  { \
    if (!(check)) \
      KM_TEST_FAILED_EX(test); \
  } \
  while (false)

#define KM_TEST_REQUIRED(check) KM_TEST_REQUIRED_EX(THIS_TEST, check)

namespace km::test
{
//! Base class for unit tests.
class KM_TEST_API Test : public Logger
{
public:
  Test(ILogDevice* t_pLogDevice = nullptr);
  ~Test();

  //! Run this test.
  //! @param t_szTestWorkingDir Path to a directory that tests can use to read/write files. If there are tests that requires some files, then those files should be placed in this directory.
  //! @param t_szFailureFileName Out parameter that will point to a string with the name of the source file where the test failed.
  //! @param t_failureLineNumber Out parameter that will contain the source line number where the test failed.
  //! @return true if the test succeeded, false otherwise. In case of failure, the two output parameters will be filled with details about where the failure occurred.
  bool Run(const char* t_szTestWorkingDir, const char*& t_szFailureFileName, int& t_failureLineNumber);

  //! @return The path to the working dir that tests can use for reading and writing files.
  const char* Dir() const;

  //! Mark this test as failed. This method is called from Run() to signal to mark the failure of the test.
  //! Use KM_TEST_FAILED or KM_TEST_REQUIRED instead of calling this method directly, because those macros
  //! will supply the correct parameter values.
  //! @param t_szFileName The source file name where the test failed.
  //! @param t_szFileName The source line number where the test failed.
  void Failure(const char* t_szFileName, int t_lineNumber);

  //! @return true if the test has failed, false otherwise.
  bool IsFailed() const;

protected:
  //! Virtual method re-implemented by concrete test classes. It executes the actual test.
  virtual void Run() = 0;

private:
  bool m_isRunning;
  bool m_isSuccessful;
  std::string m_testWorkingDir;
  const char* m_szFailureFileName;
  int m_failureLineNumber;
};
using TestFactory = std::shared_ptr<Test>(*)(ILogDevice*);

//! Struct that stores a test definition.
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
using Records = std::vector<Record>;

KM_TEST_API const Records& getTests();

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
