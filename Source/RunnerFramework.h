//!
//! @file   RunnerFramework.h
//! @author KanjiMachine
//! @brief  Unit test runner framework.
//!

#pragma once

#include "LogDevice.h"
#include "Test.h"

// KM.Common
#include <KM/Span.h>

namespace km::test
{
KM_TEST_API Span<Record const> getAllTests();
}
