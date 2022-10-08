//!
//! @file   Registration.cc
//! @author KanjiMachine
//! @brief  Test registration utility.
//!

#include "Registration.h"

#include "FrameworkPrivate.h"

// C++
#include <algorithm>
#include <vector>

namespace km::test
{
Registration::Registration(Record&& t_newRecord) :
  m_testName()
{
  // Skip tests with empty names.
  // @todo Assert.
  if (!t_newRecord.name.empty())
  {
    std::vector<Record>& records = detail::getTests();
    auto const it = std::find_if(records.cbegin(), records.cend(), [&t_newRecord](Record const& t_record) { return (t_record.name == t_newRecord.name); });
    // @todo Warning if duplicate is found.
    if (it == records.cend())
    {
      m_testName = t_newRecord.name;
      records.emplace_back(std::move(t_newRecord));
    }
  }
}

Registration::~Registration()
{
  // Unregister the test if it was registered before.
  if (!m_testName.empty())
  {
    std::vector<Record>& records = detail::getTests();
    auto const it = std::find_if(records.crbegin(), records.crend(), [this](Record const& t_record) { return t_record.name == m_testName; });
    if (it != records.crend())
    {
      // The reverse iterator's base actually points to the following element (from iterator's point of view), so the get the right one
      // we increment the reverse iterator and use its base.
      records.erase(std::next(it).base());
    }
  }
}
}
