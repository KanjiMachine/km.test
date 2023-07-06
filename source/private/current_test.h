//!
//! @file   current_test.h
//! @author KanjiMachine
//! @brief  Per-thread info about the current test.
//!

#pragma once

#include "system.h"
#include "test.h"

// KM.Common
#include <KM/StringView.h>

// C++
#include <memory>

namespace km::test::detail_test
{
struct CurrentTest
{
  TestId testId;
  IRunner& runner;
  std::size_t logIndentLevel;
  ConstStringView workingDir;
  Result result;

  CurrentTest(TestId t_testId, IRunner& t_runner, ConstStringView t_workingDir) :
    testId{ t_testId },
    runner{ t_runner },
    logIndentLevel{ 0 },
    workingDir{ t_workingDir },
    result{}
  {
  }
};

extern thread_local std::unique_ptr<CurrentTest> tl_pCurrentTest;
}
