//!
//! @file   Test.cc
//! @author KanjiMachine
//! @brief  Unit test object.
//!

#include "Test.h"

#include "CurrentTest.h"

// KM.Common
#include <KM/StringViewUtils.h>

// C++
#include <chrono>
#include <exception>

namespace km::test::detail_test
{
Test::Test(ConstStringView t_testName) :
  m_name{ toStdString(t_testName) },
  m_fnExecutor{ nullptr }
{
}

TestId Test::GetId() const noexcept
{
  return TestId{ reinterpret_cast<std::uintptr_t>(this) };
}

void Test::SetExecutor(FnExecutor t_fnExecutor) noexcept
{
  m_fnExecutor = t_fnExecutor;
}

void Test::Run(ConstStringView t_workingDir, IRunner& t_runner)
{
  // Don't run another test in the same thread.
  if ((m_fnExecutor == nullptr) || detail_test::tl_pCurrentTest)
  {
    return;
  }

  detail_test::tl_pCurrentTest = std::make_unique<CurrentTest>(t_runner, t_workingDir);
  Result& result = detail_test::tl_pCurrentTest->result;
  result.isSuccessful = true;

  t_runner.OnBeginTest(GetId());

  // Any test that throws an unhandled exception is considered as failed.
  std::chrono::steady_clock::time_point startTime, endTime;
  std::string exceptionMessage;
  try
  {
    startTime = std::chrono::steady_clock::now();
    m_fnExecutor();
    endTime = std::chrono::steady_clock::now();
  }
  catch (std::exception const& e_error)
  {
    endTime = std::chrono::steady_clock::now();
    result.isSuccessful = false;
    // An exception occurred. Save the exception's message.
    result.failedWithException = true;
    exceptionMessage = e_error.what();
    result.exceptionMessage = toConstStringView(exceptionMessage);
  }
  catch (...)
  {
    endTime = std::chrono::steady_clock::now();
    result.isSuccessful = false;
    // An unknown exception occurred.
    result.failedWithException = true;
  }

  // Compute the amount of time that the test took to finish.
  result.durationNs = std::chrono::duration_cast<std::chrono::nanoseconds>(endTime - startTime).count();

  t_runner.OnEndTest(GetId(), result);

  detail_test::tl_pCurrentTest.reset();
}
}
