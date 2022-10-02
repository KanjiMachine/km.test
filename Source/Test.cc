//!
//! @file   Test.cc
//! @author KanjiMachine
//! @brief  Base class for unit tests.
//!

#include "Test.h"

namespace km::test
{
Test::Test(ILogDevice* t_pLogDevice) :
  Logger(t_pLogDevice),
  m_isRunning(false),
  m_isSuccessful(false),
  m_testWorkingDir(),
  m_szFailureFileName(nullptr),
  m_failureLineNumber(-1)
{
}

Test::~Test()
{
}

bool Test::Run(const char* t_szTestWorkingDir, const char*& t_szFailureFileName, int& t_failureLineNumber)
{
  if (m_isRunning)
  {
    return false;
  }
  m_isRunning = true;

  m_isSuccessful = true;
  m_testWorkingDir = t_szTestWorkingDir;
  m_szFailureFileName = nullptr;
  m_failureLineNumber = -1;

  Run();

  t_szFailureFileName = m_szFailureFileName;
  t_failureLineNumber = m_failureLineNumber;

  m_isRunning = false;
  return m_isSuccessful;
}

const char* Test::Dir() const
{
  return m_testWorkingDir.c_str();
}

void Test::Failure(const char* t_szFileName, int t_lineNumber)
{
  m_szFailureFileName = t_szFileName;
  m_failureLineNumber = t_lineNumber;
  m_isSuccessful = false;
}

bool Test::IsFailed() const
{
  return !m_isSuccessful;
}

static Records& getTestsInternal()
{
  static Records s_tests;
  return s_tests;
}

const Records& getTests()
{
  return getTestsInternal();
}

Registration::Registration(Record&& t_newRecord) :
  m_testName()
{
  // Skip tests with empty names.
  // @todo Assert.
  if (!t_newRecord.name.empty())
  {
    Records& records = getTestsInternal();
    const auto it = std::find_if(records.cbegin(), records.cend(), [&t_newRecord](const Record& t_record) { return (t_record.name == t_newRecord.name); });
    // @todo Warning if duplicate is found.
    if (it == records.cend())
    {
      m_testName = t_newRecord.name;
      records.emplace_back(std::move(t_newRecord));
    }
  }
}

Registration::~Registration()
{
  // Unregister the test if it was registered before.
  if (!m_testName.empty())
  {
    Records& records = getTestsInternal();
    const auto it = std::find_if(records.crbegin(), records.crend(), [this](const Record& t_record) { return t_record.name == m_testName; });
    if (it != records.crend())
    {
      // The reverse iterator's base actually points to the following element (from iterator's point of view), so the get the right one
      // we increment the reverse iterator and use its base.
      records.erase(std::next(it).base());
    }
  }
}
}
