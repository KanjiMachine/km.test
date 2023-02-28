//!
//! @file   CurrentTest.h
//! @author KanjiMachine
//! @brief  Per-thread info about the current test.
//!

#pragma once

#include "Test.h"
#include "Logger.h"

// KM.Common
#include <KM/StringView.h>

// C++
#include <memory>

namespace km::test::detail_test
{
struct CurrentTest
{
  Result result;
  Logger logger;
  ConstStringView workingDir;

  CurrentTest(ILogDevice& t_logDevice, ConstStringView t_workingDir) :
    result{},
    logger{ &t_logDevice },
    workingDir{ t_workingDir }
  {
  }
};

inline thread_local std::unique_ptr<CurrentTest> tl_pCurrentTest;
}
