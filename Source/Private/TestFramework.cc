//!
//! @file   TestFramework.cc
//! @author KanjiMachine
//! @brief  Unit tests test framework.
//!

#include "TestFramework.h"

#include "CurrentTest.h"

namespace km::test
{
LogMessage log()
{
  return LogMessage{};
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
  LogMessage{}(t_szFormatMessage, t_formatArgs);
}

ConstStringView dir()
{
  detail_test::CurrentTest* const pCurrentTest = detail_test::tl_pCurrentTest.get();
  if (pCurrentTest)
  {
    return pCurrentTest->workingDir;
  }

  return {};
}

void failure(ConstStringView t_fileName, int t_lineNumber)
{
  detail_test::CurrentTest* const pCurrentTest = detail_test::tl_pCurrentTest.get();
  if (pCurrentTest)
  {
    pCurrentTest->result.isSuccessful = false;
    pCurrentTest->result.failureFileName = t_fileName;
    pCurrentTest->result.failureLineNumber = t_lineNumber;
  }
}

bool isFailed()
{
  detail_test::CurrentTest* const pCurrentTest = detail_test::tl_pCurrentTest.get();
  if (pCurrentTest)
  {
    return !pCurrentTest->result.isSuccessful;
  }

  return false;
}
}
