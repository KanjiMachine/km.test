//!
//! @file   km/test/log_message.inl
//! @author KanjiMachine
//! @brief  Logging utilities for unit tests.
//!

#pragma once

#include "log_message.h"

// C++
#include <utility>

namespace km::test
{
template<typename T>
LogMessage& LogMessage::operator<<(T const& t_object) &
{
  Insert(
    [](std::ostream& t_stream, void const* t_pInserterState)
    {
      t_stream << *static_cast<T const*>(t_pInserterState);
    },
    &t_object);
  return *this;
}

template<typename T>
LogMessage LogMessage::operator<<(T const& t_object) &&
{
  return std::move(operator<<(t_object));
}

inline void swap(LogMessage& t_left, LogMessage& t_right) noexcept
{
  t_left.Swap(t_right);
}
}
