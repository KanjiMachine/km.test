//!
//! @file   Test.cc
//! @author KanjiMachine
//! @brief  Base class for unit tests.
//!

#include "Test.h"

#include "TestPrivate.h"

// C++
#include <chrono>
#include <exception>

namespace km::test
{
Test::Test(std::string_view t_workingDir, ILogDevice* t_pLogDevice) :
  m_pPrivate(new Private(t_workingDir, t_pLogDevice))
{
}

Test::~Test()
{
  delete m_pPrivate;
}

Result Test::Run() noexcept
{
  detail::CurrentTest const setCurrentTest(*m_pPrivate);
  if (!setCurrentTest)
  {
    // There's already a test running in this thread (it might be this one).
    return {};
  }

  m_pPrivate->result = {};
  m_pPrivate->result.isSuccessful = true;

  std::chrono::steady_clock::time_point startTime, endTime;
  // Any test that throws an unhandled exception is considered as failed.
  try
  {
    startTime = std::chrono::steady_clock::now();
    Execute();
    endTime = std::chrono::steady_clock::now();
  }
  catch (std::exception const& e_error)
  {
    endTime = std::chrono::steady_clock::now();
    m_pPrivate->result.isSuccessful = false;
    // An exception occurred. Save the exception's message.
    m_pPrivate->result.failedWithException = true;
    m_pPrivate->result.exceptionMessage = e_error.what();
  }
  catch (...)
  {
    endTime = std::chrono::steady_clock::now();
    m_pPrivate->result.isSuccessful = false;
    // An unknown exception occurred.
    m_pPrivate->result.failedWithException = true;
  }

  // Compute the amount of time that the test took to finish.
  m_pPrivate->result.durationNs = std::chrono::duration_cast<std::chrono::nanoseconds>(endTime - startTime).count();
  return m_pPrivate->result;
}
}
