//!
//! @file   KM/Test/Registration.h
//! @author KanjiMachine
//! @brief  Test registration utility.
//!

#pragma once

// C++
#include <string>
#include <string_view>

namespace km::test
{
struct Record;
}

namespace km::test
{
//! @brief Class representing a test registration.
//! It takes care of adding/removing the test to/from the test list.
class KM_TEST_API Registration
{
public:
  template<typename TTest>
  static Registration Create(std::string_view t_testName);

  ~Registration();

private:
  explicit Registration(Record&& t_records);

private:
  //! @brief The registered test's name. If it's empty, then the test registration has failed.
  std::string m_testName;
};
}

#include "Registration.inl"
