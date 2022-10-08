//!
//! @file   Registration.inl
//! @author KanjiMachine
//! @brief  Test registration utility.
//!

#pragma once

#include "Registration.h"

#include "Test.h"

// C++
#include <memory>

namespace km::test
{
template<typename TTest>
inline Registration Registration::Create(std::string_view t_testName)
{
  Record record;
  record.name = t_testName;
  record.fnFactory = [](std::string_view t_workingDir, ILogDevice* t_pLogDevice) -> std::shared_ptr<Test> { return std::make_shared<TTest>(t_workingDir, t_pLogDevice); };

  return Registration(std::move(record));
}
}
