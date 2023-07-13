//!
//! @file   km/test/system.inl
//! @author KanjiMachine
//! @brief  Unit tests system and API for runners.
//!

#pragma once

#include "system.h"

namespace km::test
{

template<typename ScanPolicy, typename>
void scan_directory(const_string_view t_directory)
{
	ScanPolicy policy;
	scan_directory(t_directory, policy);
}

}
