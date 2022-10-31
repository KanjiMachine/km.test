//!
//! @file   KM/Test/Logger.inl
//! @author KanjiMachine
//! @brief  Object that sends log messages to a log device.
//!

#pragma once

#include "Logger.h"

// C++
#include <utility>

namespace km::test
{
template<typename T>
LoggerEntry& LoggerEntry::operator<<(T const& t_object)&
{
  Insert(MakeInserter<T>(), &t_object);
  return *this;
}

template<typename T>
LoggerEntry LoggerEntry::operator<<(T const& t_object) &&
{
  Insert(MakeInserter<T>(), &t_object);
  return std::move(*this);
}

template<typename T>
LoggerEntry::CustomInserter LoggerEntry::MakeInserter()
{
  return [](std::ostream& t_stream, void const* t_pInserterState)
    {
      t_stream << *static_cast<T const*>(t_pInserterState);
    };
}

inline void swap(LoggerEntry& t_left, LoggerEntry& t_right) noexcept
{
  t_left.Swap(t_right);
}
}
