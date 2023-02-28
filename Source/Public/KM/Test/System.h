//!
//! @file   KM/Test/System.h
//! @author KanjiMachine
//! @brief  Unit tests system and API for runners.
//!

#pragma once

#include "RunnerFramework.h"

namespace km::test
{
class KM_TEST_API System
{
public:
	System();
	~System();

private:
	void* m_pState;
};
}
