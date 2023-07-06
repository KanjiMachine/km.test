//!
//! @file   current_test.cc
//! @author KanjiMachine
//! @brief  Per-thread info about the current test.
//!

#include "current_test.h"

namespace km::test::detail_test
{
// We're not using 'inline thread_local' due to compile issues with GCC + MinGW under Cygwin:
// > multiple definition of `TLS init function for km::test::detail_test::tl_pCurrentTest'
// It seems to be a bug in Cygwin MinGW binutils; as a workaround, we split declaration with extern and definition.
thread_local std::unique_ptr<CurrentTest> tl_pCurrentTest;
}
