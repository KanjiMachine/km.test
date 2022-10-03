//!
//! @file   FrameworkPrivate.cc
//! @author KanjiMachine
//! @brief  Unit test framework utilities (private header).
//!

#pragma once

#include "FrameworkPrivate.h"

namespace km::test::detail
{
std::vector<Record>& getTests()
{
  static std::vector<Record> s_tests;
  return s_tests;
}
}
