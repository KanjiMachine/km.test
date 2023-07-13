//!
//! @file   km/test/log_message.inl
//! @author KanjiMachine
//! @brief  Logging utilities for unit tests.
//!

#pragma once

// C++
#include <utility>

#include "log_message.h"

namespace km::test
{

template<typename T>
log_message& log_message::operator<<(T const& t_object) &
{
	insert(
		[](std::ostream& t_stream, void const* t_state)
		{
			t_stream << *static_cast<T const*>(t_state);
		},
		&t_object);
	return *this;
}

template<typename T>
log_message log_message::operator<<(T const& t_object) &&
{
	return std::move(operator<<(t_object));
}

inline void swap(log_message& t_left, log_message& t_right) noexcept
{
	t_left.swap(t_right);
}

}
