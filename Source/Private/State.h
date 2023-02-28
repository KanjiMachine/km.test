//!
//! @file   State.h
//! @author KanjiMachine
//! @brief  Unit tests system state.
//!

#pragma once

// C++
#include <memory>

namespace km::test::detail_test
{
class State
{
public:
	State();
	~State();
};

inline std::unique_ptr<State> s_pState;
}
