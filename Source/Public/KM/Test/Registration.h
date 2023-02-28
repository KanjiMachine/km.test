//!
//! @file   KM/Test/Registration.h
//! @author KanjiMachine
//! @brief  Test registration utility.
//!

#pragma once

// KM.Common
#include <KM/StringView.h>

// C++
#include <string>

namespace km::test
{
//! @brief Signature of test executor functions.
using FnExecutor = void(*)();

//! @brief Test registration class.
//! KM_TEST() employs this class to perform test registration during static initialization.
class KM_TEST_API Registration
{
public:
  Registration(ConstStringView t_testName, FnExecutor t_fnTestExecutor);
  ~Registration();

private:
  //! @brief The registered test's name. If it's empty, then the test registration has failed.
  std::string m_testName;
};
}
