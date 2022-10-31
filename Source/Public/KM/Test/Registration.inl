//!
//! @file   KM/Test/Registration.inl
//! @author KanjiMachine
//! @brief  Test registration utility.
//!

#pragma once

#include "Registration.h"

#include "Test.h"

namespace km::test
{
template<typename TTest>
inline Registration Registration::Create(std::string_view t_testName)
{
  Record record;
  record.name = t_testName;
  record.fnRun =
    [](std::string_view t_workingDir, ILogDevice* t_pLogDevice) -> Result
    {
      TTest test(t_workingDir, t_pLogDevice);
      return test.Run();
    };

  return Registration(std::move(record));
}
}
