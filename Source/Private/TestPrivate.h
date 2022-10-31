//!
//! @file   TestPrivate.h
//! @author KanjiMachine
//! @brief  Base class for unit tests (private header).
//!

#pragma once

#include "Test.h"

#include "Logger.h"

// C++
#include <string_view>

namespace km::test
{
struct ILogDevice;
}

namespace km::test
{
struct Test::Private
{
  Result           result;
  Logger           logger;
  std::string_view workingDir;

  Private(std::string_view t_workingDir, ILogDevice* t_pLogDevice);
};

namespace detail
{
//! @brief RAII class that provides the per-thread active test and a way to switch it.
class CurrentTest
{
public:
  CurrentTest(Test::Private& t_test);
  ~CurrentTest();

  explicit operator bool() const { return (m_pTest != nullptr); }

  static Test::Private* Get() { return s_pCurrentTest; }

private:
  Test::Private* m_pTest;

  //! @brief The test being executed.
  //! The variable is thread-local in order to allow tests to be parallelized and still refer to the correct test.
  static thread_local Test::Private* s_pCurrentTest;
};
}
}
