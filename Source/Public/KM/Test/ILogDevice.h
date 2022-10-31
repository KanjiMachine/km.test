//!
//! @file   KM/Test/ILogDevice.h
//! @author KanjiMachine
//! @brief  Interface for log devices.
//!

#pragma once

// C++
#include <string_view>

namespace km::test
{
//! Interface for log devices.
struct ILogDevice
{
  virtual ~ILogDevice() {}

  virtual void Log(std::string_view t_message) = 0;
};
}
