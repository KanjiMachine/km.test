//!
//! @file   Test.cc
//! @author KanjiMachine
//! @brief  Base class for unit tests.
//!

#include "Test.h"

#include "CurrentTest.h"

// KM.Common
#include <KM/StringViewUtils.h>

// C++
#include <chrono>
#include <exception>

namespace km::test
{
Test::Test(ConstStringView t_testName) :
  m_name{ toStdString(t_testName) },
  m_fnExecutor{ nullptr }
{
}

void Test::SetExecutor(FnExecutor t_fnExecutor) noexcept
{
  m_fnExecutor = t_fnExecutor;
}

Result Test::Run(ConstStringView t_workingDir, ILogDevice& t_logDevice) const noexcept
{
  Result result;
  // Don't run another test in the same thread.
  if (m_fnExecutor && (detail_test::tl_pCurrentTest == nullptr))
  {
    detail_test::tl_pCurrentTest = std::make_unique<detail_test::CurrentTest>(t_logDevice, t_workingDir);
    Result& currentResult = detail_test::tl_pCurrentTest->result;
    currentResult.isSuccessful = true;

    // Any test that throws an unhandled exception is considered as failed.
    std::chrono::steady_clock::time_point startTime, endTime;
    try
    {
      startTime = std::chrono::steady_clock::now();
      m_fnExecutor();
      endTime = std::chrono::steady_clock::now();
    }
    catch (std::exception const& e_error)
    {
      endTime = std::chrono::steady_clock::now();
      currentResult.isSuccessful = false;
      // An exception occurred. Save the exception's message.
      currentResult.failedWithException = true;
      currentResult.exceptionMessage = e_error.what();
    }
    catch (...)
    {
      endTime = std::chrono::steady_clock::now();
      currentResult.isSuccessful = false;
      // An unknown exception occurred.
      currentResult.failedWithException = true;
    }

    // Compute the amount of time that the test took to finish.
    currentResult.durationNs = std::chrono::duration_cast<std::chrono::nanoseconds>(endTime - startTime).count();

    result = currentResult;
    detail_test::tl_pCurrentTest.reset();
  }

  return result;
}
}
