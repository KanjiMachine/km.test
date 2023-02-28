//!
//! @file   System.cc
//! @author KanjiMachine
//! @brief  Unit tests system and API for runners.
//!

#include "System.h"

#include "State.h"

namespace km::test
{
System::System() :
	m_pState{}
{
	if (detail_test::s_pState == nullptr)
	{
		detail_test::s_pState = std::make_unique<detail_test::State>();
		m_pState = detail_test::s_pState.get();
	}
}

System::~System()
{
	if (detail_test::s_pState.get() == m_pState)
	{
		detail_test::s_pState.reset();
	}
}
}
