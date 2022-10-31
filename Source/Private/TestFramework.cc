//!
//! @file   TestFramework.cc
//! @author KanjiMachine
//! @brief  Unit tests test framework.
//!

#include "TestFramework.h"

#include "FrameworkPrivate.h"
#include "TestPrivate.h"

namespace km::test
{
LogIndent::LogIndent(std::size_t t_indentLevel) :
  m_indentLevel(0)
{
  if (t_indentLevel > 0)
  {
    Test::Private* const pCurrentTest = detail::CurrentTest::Get();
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
    Test::Private* const pCurrentTest = detail::CurrentTest::Get();
    if (pCurrentTest)
    {
      pCurrentTest->logger.RemoveIndent(m_indentLevel);
    }
  }
}

LoggerEntry log()
{
  Test::Private* const pCurrentTest = detail::CurrentTest::Get();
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
  Test::Private* const pCurrentTest = detail::CurrentTest::Get();
  if (pCurrentTest)
  {

    pCurrentTest->logger.Log()(t_szFormatMessage, t_formatArgs);
  }
}

std::string_view dir()
{
  Test::Private* const pCurrentTest = detail::CurrentTest::Get();
  if (pCurrentTest)
  {
    return pCurrentTest->workingDir;
  }

  return {};
}

void failure(std::string_view t_fileName, int t_lineNumber)
{
  Test::Private* const pCurrentTest = detail::CurrentTest::Get();
  if (pCurrentTest)
  {
    pCurrentTest->result.isSuccessful = false;
    pCurrentTest->result.failureFileName = t_fileName;
    pCurrentTest->result.failureLineNumber = t_lineNumber;
  }
}

bool isFailed()
{
  Test::Private* const pCurrentTest = detail::CurrentTest::Get();
  if (pCurrentTest)
  {
    return !pCurrentTest->result.isSuccessful;
  }

  return false;
}
}
