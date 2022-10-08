//!
//! @file   Test.cc
//! @author KanjiMachine
//! @brief  Base class for unit tests.
//!

#include "Test.h"

#include "TestPrivate.h"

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
  Execute();
  return m_pPrivate->result;
}
}
