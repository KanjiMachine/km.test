//!
//! @file   State.cc
//! @author KanjiMachine
//! @brief  Unit tests system state.
//!

#include "State.h"

#include "RunnerFramework.h"

namespace km::test::detail_test
{
State::State()
{
}

State::~State()
{
	unloadAllTestModules();
}
}
