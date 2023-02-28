//!
//! @file   RunnerFramework.cc
//! @author KanjiMachine
//! @brief  Unit test runner framework.
//!

#include "RunnerFramework.h"

#include "FrameworkPrivate.h"
#include "Module.h"

// KM.Common
#include <KM/SpanUtils.h>

// C++
#include <algorithm>
#include <filesystem>
#include <string>
#include <utility>
#include <vector>

namespace km::test
{
Span<Test const> getAllTests()
{
  return toSpan(detail::getTests());
}
}
