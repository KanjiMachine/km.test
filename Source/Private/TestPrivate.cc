//!
//! @file   TestPrivate.cc
//! @author KanjiMachine
//! @brief  Base class for unit tests (private header).
//!

#include "TestPrivate.h"

namespace km::test
{
Test::Private::Private(std::string_view t_workingDir, ILogDevice* t_pLogDevice) :
  result(),
  logger(t_pLogDevice),
  workingDir(t_workingDir)
{
}

namespace detail
{
CurrentTest::CurrentTest(Test::Private& t_test) :
  m_pTest(nullptr)
{
  Test::Private*& pCurrentTest = s_pCurrentTest;
  if (pCurrentTest == nullptr)
  {
    pCurrentTest = &t_test;
    m_pTest = &t_test;
  }
}

CurrentTest::~CurrentTest()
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

thread_local Test::Private* CurrentTest::s_pCurrentTest = nullptr;
}
}
