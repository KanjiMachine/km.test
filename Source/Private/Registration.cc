//!
//! @file   Registration.cc
//! @author KanjiMachine
//! @brief  Test registration utility.
//!

#include "Registration.h"

#include "FrameworkPrivate.h"

// KM.Common
#include <KM/StringViewUtils.h>

// C++
#include <algorithm>
#include <vector>

namespace km::test
{
Registration::Registration(ConstStringView t_testName, FnExecutor t_fnTestExecutor) :
  m_testName{}
{
  // Skip tests with invalid names and/or executor functions.
  // @todo Assert.
  if (!t_testName.IsEmpty() && t_fnTestExecutor)
  {
    std::string testName = toStdString(t_testName);
    std::vector<Test>& records = detail::getTests();
    auto const it = std::find_if(records.cbegin(), records.cend(), [&testName](Test const& t_record) { return (t_record.GetName() == testName); });
    // @todo Warning if duplicate is found.
    if (it == records.cend())
    {
      m_testName = std::move(testName);
      Test newTest{ t_testName };
      newTest.SetExecutor(t_fnTestExecutor);
      records.push_back(std::move(newTest));
    }
  }
}

Registration::~Registration()
{
  // Unregister the test if it was registered before.
  if (!m_testName.empty())
  {
    std::vector<Test>& records = detail::getTests();
    auto const it = std::find_if(records.crbegin(), records.crend(), [this](Test const& t_record) { return t_record.GetName() == m_testName; });
    if (it != records.crend())
    {
      // The reverse iterator's base actually points to the following element (from iterator's point of view), so the get the right one
      // we increment the reverse iterator and use its base.
      records.erase(std::next(it).base());
    }
  }
}
}
