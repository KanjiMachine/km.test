//!
//! @file   FrameworkPrivate.cc
//! @author KanjiMachine
//! @brief  Unit test framework utilities (private header).
//!

#include "FrameworkPrivate.h"

namespace km::test::detail
{
std::vector<Test>& getTests()
{
  static std::vector<Test> s_tests;
  return s_tests;
}
}
