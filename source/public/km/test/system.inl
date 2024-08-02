//!
//! \file   km/test/system.inl
//! \author KanjiMachine
//! \brief  Unit tests system and API for runners.
//!

#pragma once

#include "system.h"

namespace km::test
{

template<typename ScanPolicy, typename ...Args, std::enable_if_t<std::is_constructible_v<ScanPolicy, Args...>>*>
void scan_directory(const_string_view t_directory, Args&& ...t_scan_policy_args)
{
	ScanPolicy policy{ std::forward<Args>(t_scan_policy_args)... };
	scan_directory(t_directory, policy);
}

}
