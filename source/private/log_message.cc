//!
//! @file   log_message.cc
//! @author KanjiMachine
//! @brief  Logging utilities for unit tests.
//!

#include "log_message.h"

#include "current_test.h"
#include "system.h"

// KM.Common
#include <KM/StringViewUtils.h>

// C++
#include <cstdio>
#include <iomanip>
#include <sstream>

namespace km::test
{
struct LogMessage::Private
{
  std::stringstream buffer;
};

LogMessage::LogMessage() :
  m_pPrivate(new Private{})
{
  detail_test::CurrentTest const* const pCurrentTest = detail_test::tl_pCurrentTest.get();
  if (pCurrentTest)
  {
    // Apply the current indentation settings.
    m_pPrivate->buffer << std::setw(pCurrentTest->logIndentLevel * 2) << std::setfill(' ') << "";
  }
}

LogMessage::LogMessage(LogMessage&& t_other) noexcept :
  m_pPrivate(std::exchange(t_other.m_pPrivate, nullptr))
{
}

LogMessage::~LogMessage()
{
  if (m_pPrivate)
  {
    detail_test::CurrentTest const* const pCurrentTest = detail_test::tl_pCurrentTest.get();
    if (pCurrentTest)
    {
      pCurrentTest->runner.OnLog(pCurrentTest->testId, toConstStringView(m_pPrivate->buffer.str()));
    }
    delete m_pPrivate;
  }
}

LogMessage& LogMessage::operator=(LogMessage t_other) noexcept
{
  Swap(t_other);
  return *this;
}

void LogMessage::Swap(LogMessage& t_other) noexcept
{
  using std::swap;
  swap(m_pPrivate, t_other.m_pPrivate);
}

LogMessage& LogMessage::operator()(char const* t_szFormatString, ...) &
{
  std::va_list args;
  va_start(args, t_szFormatString);
  Insert(t_szFormatString, args);
  va_end(args);
  return *this;
}

LogMessage LogMessage::operator()(char const* t_szFormatString, ...) &&
{
  std::va_list args;
  va_start(args, t_szFormatString);
  Insert(t_szFormatString, args);
  va_end(args);
  return std::move(*this);
}

LogMessage& LogMessage::operator()(char const* t_szFormatString, std::va_list t_formatArgs) &
{
  Insert(t_szFormatString, t_formatArgs);
  return *this;
}

LogMessage LogMessage::operator()(char const* t_szFormatString, std::va_list t_formatArgs) &&
{
  return std::move(operator()(t_szFormatString, t_formatArgs));
}

LogMessage& LogMessage::operator<<(unsigned int t_value) &
{
  Insert(t_value);
  return *this;
}

LogMessage LogMessage::operator<<(unsigned int t_value) &&
{
  return std::move(operator<<(t_value));
}

LogMessage& LogMessage::operator<<(unsigned char t_value) &
{
  Insert(t_value);
  return *this;
}

LogMessage LogMessage::operator<<(unsigned char t_value) &&
{
  return std::move(operator<<(t_value));
}

LogMessage& LogMessage::operator<<(unsigned short t_value) &
{
  Insert(t_value);
  return *this;
}

LogMessage LogMessage::operator<<(unsigned short t_value) &&
{
  return std::move(operator<<(t_value));
}

LogMessage& LogMessage::operator<<(unsigned long t_value) &
{
  Insert(t_value);
  return *this;
}

LogMessage LogMessage::operator<<(unsigned long t_value) &&
{
  return std::move(operator<<(t_value));
}

LogMessage& LogMessage::operator<<(unsigned long long t_value) &
{
  Insert(t_value);
  return *this;
}

LogMessage LogMessage::operator<<(unsigned long long t_value) &&
{
  return std::move(operator<<(t_value));
}

LogMessage& LogMessage::operator<<(signed int t_value) &
{
  Insert(t_value);
  return *this;
}

LogMessage LogMessage::operator<<(signed int t_value) &&
{
  return std::move(operator<<(t_value));
}

LogMessage& LogMessage::operator<<(signed char t_value) &
{
  Insert(t_value);
  return *this;
}

LogMessage LogMessage::operator<<(signed char t_value) &&
{
  return std::move(operator<<(t_value));
}

LogMessage& LogMessage::operator<<(signed short t_value) &
{
  Insert(t_value);
  return *this;
}

LogMessage LogMessage::operator<<(signed short t_value) &&
{
  return std::move(operator<<(t_value));
}

LogMessage& LogMessage::operator<<(signed long t_value) &
{
  Insert(t_value);
  return *this;
}

LogMessage LogMessage::operator<<(signed long t_value) &&
{
  return std::move(operator<<(t_value));
}

LogMessage& LogMessage::operator<<(signed long long t_value) &
{
  Insert(t_value);
  return *this;
}

LogMessage LogMessage::operator<<(signed long long t_value) &&
{
  return std::move(operator<<(t_value));
}

LogMessage& LogMessage::operator<<(char t_value) &
{
  Insert(t_value);
  return *this;
}

LogMessage LogMessage::operator<<(char t_value) &&
{
  return std::move(operator<<(t_value));
}

LogMessage& LogMessage::operator<<(bool t_value) &
{
  Insert(t_value);
  return *this;
}

LogMessage LogMessage::operator<<(bool t_value) &&
{
  return std::move(operator<<(t_value));
}

LogMessage& LogMessage::operator<<(float t_value) &
{
  Insert(t_value);
  return *this;
}

LogMessage LogMessage::operator<<(float t_value) &&
{
  return std::move(operator<<(t_value));
}

LogMessage& LogMessage::operator<<(double t_value) &
{
  Insert(t_value);
  return *this;
}

LogMessage LogMessage::operator<<(double t_value) &&
{
  return std::move(operator<<(t_value));
}

LogMessage& LogMessage::operator<<(long double t_value) &
{
  Insert(t_value);
  return *this;
}

LogMessage LogMessage::operator<<(long double t_value) &&
{
  return std::move(operator<<(t_value));
}

LogMessage& LogMessage::operator<<(char const* t_szValue) &
{
  Insert(toStringView(t_szValue));
  return *this;
}

LogMessage LogMessage::operator<<(char const* t_szValue) &&
{
  return std::move(operator<<(t_szValue));
}

LogMessage& LogMessage::operator<<(std::string const& t_value) &
{
  Insert(t_value);
  return *this;
}

LogMessage LogMessage::operator<<(std::string const& t_value) &&
{
  return std::move(operator<<(t_value));
}

LogMessage& LogMessage::operator<<(StringView t_value) &
{
  Insert(t_value);
  return *this;
}

LogMessage LogMessage::operator<<(StringView t_value) &&
{
  return std::move(operator<<(t_value));
}

LogMessage& LogMessage::operator<<(ConstStringView t_value) &
{
  Insert(t_value);
  return *this;
}

LogMessage LogMessage::operator<<(ConstStringView t_value) &&
{
  return std::move(operator<<(t_value));
}

LogMessage& LogMessage::operator<<(void const* t_pValue) &
{
  Insert(t_pValue);
  return *this;
}

LogMessage LogMessage::operator<<(void const* t_pValue) &&
{
  return std::move(operator<<(t_pValue));
}

void LogMessage::Insert(char const* t_szFormatString, std::va_list t_formatArgs)
{
  if (m_pPrivate)
  {
    std::va_list args;

    va_copy(args, t_formatArgs);
    int const count = std::vsnprintf(nullptr, 0, t_szFormatString, args);
    va_end(args);

    if (count > 0)
    {
      std::size_t const bufferSize = std::size_t(count) + 1;
      std::unique_ptr<char[]> pBuffer = std::make_unique<char[]>(bufferSize);

      va_copy(args, t_formatArgs);
      std::vsnprintf(pBuffer.get(), bufferSize, t_szFormatString, args);
      va_end(args);

      m_pPrivate->buffer.write(pBuffer.get(), count);
    }
  }
}

void LogMessage::Insert(CustomInserter t_fnInserter, void const* t_pInserterState)
{
  if (m_pPrivate)
  {
    t_fnInserter(m_pPrivate->buffer, t_pInserterState);
  }
}

template<typename T>
void LogMessage::Insert(T const& t_value)
{
  if (m_pPrivate)
  {
    m_pPrivate->buffer << t_value;
  }
}

LogIndent::LogIndent(std::size_t t_indentLevel) :
  m_indentLevel(0)
{
  if (t_indentLevel > 0)
  {
    detail_test::CurrentTest* const pCurrentTest = detail_test::tl_pCurrentTest.get();
    if (pCurrentTest)
    {
      m_indentLevel = t_indentLevel;
      pCurrentTest->logIndentLevel += t_indentLevel;
    }
  }
}

LogIndent::~LogIndent()
{
  if (m_indentLevel > 0)
  {
    detail_test::CurrentTest* const pCurrentTest = detail_test::tl_pCurrentTest.get();
    if (pCurrentTest)
    {
      pCurrentTest->logIndentLevel -= m_indentLevel;
    }
  }
}
}
