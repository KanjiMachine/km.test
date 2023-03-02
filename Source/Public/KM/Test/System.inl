//!
//! @file   KM/Test/System.inl
//! @author KanjiMachine
//! @brief  Unit tests system and API for runners.
//!

#pragma once

#include "System.h"

namespace km::test
{
template<typename TScanPolicy, typename>
void scanDirectory(ConstStringView t_directory)
{
	TScanPolicy scanPolicy;
	scanDirectory(t_directory, scanPolicy);
}
}
