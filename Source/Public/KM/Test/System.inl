//!
//! @file   KM/Test/System.inl
//! @author KanjiMachine
//! @brief  Unit tests system and API for runners.
//!

#pragma once

#include "System.h"

namespace km::test
{
template<typename TPolicy, typename>
int scanDirectory(ConstStringView t_directory)
{
	TPolicy policy;
	return scanDirectory(t_directory, policy);
}
}
