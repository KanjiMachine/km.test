//!
//! @file   Registration.cc
//! @author KanjiMachine
//! @brief  Test registration utility.
//!

#include "Registration.h"

#include "State.h"

// KM.Common
#include <KM/StringViewUtils.h>

namespace km::test
{
Registration::Registration(ConstStringView t_testName, FnExecutor t_fnTestExecutor) :
  m_testName{}
{
  if (detail_test::s_pState && detail_test::s_pState->RegisterTest(t_testName, t_fnTestExecutor).IsValid())
  {
    m_testName = toStdString(t_testName);
  }
}

Registration::~Registration()
{
  // Unregister the test if it was registered before.
  if (!m_testName.empty() && detail_test::s_pState)
  {
    detail_test::s_pState->UnregisterTest(toConstStringView(m_testName));
  }
}
}
