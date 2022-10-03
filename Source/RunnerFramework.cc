//!
//! @file   RunnerFramework.cc
//! @author KanjiMachine
//! @brief  Unit test runner framework.
//!

#include "RunnerFramework.h"

#include "FrameworkPrivate.h"

// KM.Common
#include <KM/SpanUtils.h>

namespace km::test
{
Span<Record const> getAllTests()
{
  return ToSpan(detail::getTests());
}
}
