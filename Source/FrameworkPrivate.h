//!
//! @file   FrameworkPrivate.h
//! @author KanjiMachine
//! @brief  Unit test framework utilities (private header).
//!

#pragma once

#include "Test.h"

// C++
#include <vector>

namespace km::test::detail
{
std::vector<Record>& getTests();
}
