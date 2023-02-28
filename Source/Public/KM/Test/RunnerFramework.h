//!
//! @file   KM/Test/RunnerFramework.h
//! @author KanjiMachine
//! @brief  Unit test runner framework.
//!

#pragma once

#include "Test.h"

// KM.Common
#include <KM/Span.h>

namespace km::test
{
//! @brief Get all the available tests.
//! @return A span of test records.
KM_TEST_API Span<Test const> getAllTests();
}
