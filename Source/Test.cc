//!
//! @file   Test.cc
//! @author KanjiMachine
//! @brief  Base class for unit tests.
//!

#include "Test.h"

#include "FrameworkPrivate.h"
#include "LogDevice.h"

namespace km::test
{
struct Test::Private
{
  Result           result;
  Logger           logger;
  std::string_view workingDir;

  Private(std::string_view t_workingDir, ILogDevice* t_pLogDevice) :
    result(),
    logger(t_pLogDevice),
    workingDir(t_workingDir)
  {
  }
};

namespace detail_Test
{
//! @brief RAII class that provides the per-thread active test and a way to switch it.
class CurrentTest
{
public:
  CurrentTest(Test::Private& t_test) :
    m_pTest(nullptr)
  {
    Test::Private*& pCurrentTest = s_pCurrentTest;
    if (pCurrentTest == nullptr)
    {
      pCurrentTest = &t_test;
      m_pTest = &t_test;
    }
  }

  ~CurrentTest()
  {
    if (m_pTest)
    {
      Test::Private*& pCurrentTest = s_pCurrentTest;
      if (pCurrentTest == m_pTest)
      {
        pCurrentTest = nullptr;
      }
    }
  }

  explicit operator bool() const { return (m_pTest != nullptr); }

  static Test::Private* Get() { return s_pCurrentTest; }

private:
  Test::Private* m_pTest;

  //! @brief The test being executed.
  //! The variable is thread-local in order to allow tests to be parallelized and still refer to the correct test.
  inline static thread_local Test::Private* s_pCurrentTest = nullptr;
};
}

Test::Test(std::string_view t_workingDir, ILogDevice* t_pLogDevice) :
  m_pPrivate(new Private(t_workingDir, t_pLogDevice))
{
}

Test::~Test()
{
  delete m_pPrivate;
}

Result Test::Run()
{
  detail_Test::CurrentTest const setCurrentTest(*m_pPrivate);
  if (!setCurrentTest)
  {
    // There's already a test running in this thread (it might be this one).
    return {};
  }

  m_pPrivate->result = {};
  m_pPrivate->result.isSuccessful = true;
  Execute();
  return m_pPrivate->result;
}

LogIndent::LogIndent(std::size_t t_indentLevel) :
  m_indentLevel(0)
{
  if (t_indentLevel > 0)
  {
    Test::Private* const pCurrentTest = detail_Test::CurrentTest::Get();
    if (pCurrentTest)
    {
      m_indentLevel = t_indentLevel;
      pCurrentTest->logger.AddIndent(t_indentLevel);
    }
  }
}

LogIndent::~LogIndent()
{
  if (m_indentLevel > 0)
  {
    Test::Private* const pCurrentTest = detail_Test::CurrentTest::Get();
    if (pCurrentTest)
    {
      pCurrentTest->logger.RemoveIndent(m_indentLevel);
    }
  }
}

LoggerEntry log()
{
  Test::Private* const pCurrentTest = detail_Test::CurrentTest::Get();
  if (pCurrentTest)
  {
    return pCurrentTest->logger.Log();
  }

  return LoggerEntry(nullptr);
}

void log(char const* t_szFormatMessage, ...)
{
  std::va_list formatArgs;
  va_start(formatArgs, t_szFormatMessage);
  logv(t_szFormatMessage, formatArgs);
  va_end(formatArgs);
}

void logv(char const* t_szFormatMessage, std::va_list t_formatArgs)
{
  Test::Private* const pCurrentTest = detail_Test::CurrentTest::Get();
  if (pCurrentTest)
  {

    pCurrentTest->logger.Log()(t_szFormatMessage, t_formatArgs);
  }
}

std::string_view dir()
{
  Test::Private* const pCurrentTest = detail_Test::CurrentTest::Get();
  if (pCurrentTest)
  {
    return pCurrentTest->workingDir;
  }

  return {};
}

void failure(std::string_view t_fileName, int t_lineNumber)
{
  Test::Private* const pCurrentTest = detail_Test::CurrentTest::Get();
  if (pCurrentTest)
  {
    pCurrentTest->result.isSuccessful = false;
    pCurrentTest->result.failureFileName = t_fileName;
    pCurrentTest->result.failureLineNumber = t_lineNumber;
  }
}

bool isFailed()
{
  Test::Private* const pCurrentTest = detail_Test::CurrentTest::Get();
  if (pCurrentTest)
  {
    return !pCurrentTest->result.isSuccessful;
  }

  return false;
}

Registration::Registration(Record&& t_newRecord) :
  m_testName()
{
  // Skip tests with empty names.
  // @todo Assert.
  if (!t_newRecord.name.empty())
  {
    std::vector<Record>& records = detail::getTests();
    auto const it = std::find_if(records.cbegin(), records.cend(), [&t_newRecord](Record const& t_record) { return (t_record.name == t_newRecord.name); });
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
    std::vector<Record>& records = detail::getTests();
    auto const it = std::find_if(records.crbegin(), records.crend(), [this](Record const& t_record) { return t_record.name == m_testName; });
    if (it != records.crend())
    {
      // The reverse iterator's base actually points to the following element (from iterator's point of view), so the get the right one
      // we increment the reverse iterator and use its base.
      records.erase(std::next(it).base());
    }
  }
}
}
