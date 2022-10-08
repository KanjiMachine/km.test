//!
//! @file   Test.cc
//! @author KanjiMachine
//! @brief  Base class for unit tests.
//!

#include "Test.h"

#include "TestPrivate.h"

// C++
#include <chrono>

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

Result Test::Run()
{
  detail::CurrentTest const setCurrentTest(*m_pPrivate);
  if (!setCurrentTest)
  {
    // There's already a test running in this thread (it might be this one).
    return {};
  }

  m_pPrivate->result = {};
  m_pPrivate->result.isSuccessful = true;

  std::chrono::steady_clock::time_point const startTime = std::chrono::steady_clock::now();
  Execute();
  std::chrono::steady_clock::time_point const endTime = std::chrono::steady_clock::now();

  // Compute the amount of time that the test took to finish.
  m_pPrivate->result.durationNs = std::chrono::duration_cast<std::chrono::nanoseconds>(endTime - startTime).count();
  return m_pPrivate->result;
}
}
