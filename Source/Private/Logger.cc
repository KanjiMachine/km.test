//!
//! @file   Logger.cc
//! @author KanjiMachine
//! @brief  Logging abstraction for unit tests.
//!

#include "Logger.h"

#include "ILogDevice.h"

// C++
#include <cstdio>
#include <iomanip>
#include <sstream>

namespace km::test
{
Logger::Logger(ILogDevice* t_pLogDevice) :
  m_pLogDevice(t_pLogDevice),
  m_indentLevel(0)
{
}

Logger::~Logger()
{
}

LoggerEntry Logger::Log() const
{
  LoggerEntry entry(m_pLogDevice);
  if (m_indentLevel > 0)
  {
    entry << std::setw(m_indentLevel * 2) << std::setfill(' ') << "";
  }
  return entry;
}

void Logger::AddIndent(std::size_t t_indentLevel)
{
  m_indentLevel += t_indentLevel;
}

void Logger::RemoveIndent(std::size_t t_indentLevel)
{
  m_indentLevel -= t_indentLevel;
}

struct LoggerEntry::Private
{
  std::stringstream buffer;
  ILogDevice* pOwner;

  Private(ILogDevice* t_pOwner) :
    buffer(),
    pOwner(t_pOwner)
  {
  }
};

LoggerEntry::LoggerEntry(ILogDevice* t_pOwner) :
  m_pPrivate(new Private(t_pOwner))
{
}

LoggerEntry::LoggerEntry(LoggerEntry&& t_other) noexcept :
  m_pPrivate(std::exchange(t_other.m_pPrivate, nullptr))
{
}

LoggerEntry::~LoggerEntry()
{
  if (m_pPrivate)
  {
    if (m_pPrivate->pOwner)
    {
      m_pPrivate->pOwner->Log(m_pPrivate->buffer.str());
    }

    delete m_pPrivate;
  }
}

LoggerEntry& LoggerEntry::operator=(LoggerEntry t_other)
{
  Swap(t_other);
  return *this;
}

void LoggerEntry::Swap(LoggerEntry& t_other) noexcept
{
  using std::swap;
  swap(m_pPrivate, t_other.m_pPrivate);
}

LoggerEntry& LoggerEntry::operator()(char const* t_szFormatString, ...) &
{
  std::va_list args;
  va_start(args, t_szFormatString);
  Insert(t_szFormatString, args);
  va_end(args);
  return *this;
}

LoggerEntry LoggerEntry::operator()(char const* t_szFormatString, ...) &&
{
  std::va_list args;
  va_start(args, t_szFormatString);
  Insert(t_szFormatString, args);
  va_end(args);
  return std::move(*this);
}

LoggerEntry& LoggerEntry::operator()(char const* t_szFormatString, std::va_list t_formatArgs) &
{
  Insert(t_szFormatString, t_formatArgs);
  return *this;
}

LoggerEntry LoggerEntry::operator()(char const* t_szFormatString, std::va_list t_formatArgs) &&
{
  Insert(t_szFormatString, t_formatArgs);
  return std::move(*this);
}

LoggerEntry& LoggerEntry::operator<<(unsigned int t_value) &
{
  Insert(t_value);
  return *this;
}

LoggerEntry LoggerEntry::operator<<(unsigned int t_value) &&
{
  Insert(t_value);
  return std::move(*this);
}

LoggerEntry& LoggerEntry::operator<<(unsigned char t_value) &
{
  Insert(t_value);
  return *this;
}

LoggerEntry LoggerEntry::operator<<(unsigned char t_value) &&
{
  Insert(t_value);
  return std::move(*this);
}

LoggerEntry& LoggerEntry::operator<<(unsigned short t_value) &
{
  Insert(t_value);
  return *this;
}

LoggerEntry LoggerEntry::operator<<(unsigned short t_value) &&
{
  Insert(t_value);
  return std::move(*this);
}

LoggerEntry& LoggerEntry::operator<<(unsigned long t_value) &
{
  Insert(t_value);
  return *this;
}

LoggerEntry LoggerEntry::operator<<(unsigned long t_value) &&
{
  Insert(t_value);
  return std::move(*this);
}

LoggerEntry& LoggerEntry::operator<<(unsigned long long t_value) &
{
  Insert(t_value);
  return *this;
}

LoggerEntry LoggerEntry::operator<<(unsigned long long t_value) &&
{
  Insert(t_value);
  return std::move(*this);
}

LoggerEntry& LoggerEntry::operator<<(signed int t_value) &
{
  Insert(t_value);
  return *this;
}

LoggerEntry LoggerEntry::operator<<(signed int t_value) &&
{
  Insert(t_value);
  return std::move(*this);
}

LoggerEntry& LoggerEntry::operator<<(signed char t_value) &
{
  Insert(t_value);
  return *this;
}

LoggerEntry LoggerEntry::operator<<(signed char t_value) &&
{
  Insert(t_value);
  return std::move(*this);
}

LoggerEntry& LoggerEntry::operator<<(signed short t_value) &
{
  Insert(t_value);
  return *this;
}

LoggerEntry LoggerEntry::operator<<(signed short t_value) &&
{
  Insert(t_value);
  return std::move(*this);
}

LoggerEntry& LoggerEntry::operator<<(signed long t_value) &
{
  Insert(t_value);
  return *this;
}

LoggerEntry LoggerEntry::operator<<(signed long t_value) &&
{
  Insert(t_value);
  return std::move(*this);
}

LoggerEntry& LoggerEntry::operator<<(signed long long t_value) &
{
  Insert(t_value);
  return *this;
}

LoggerEntry LoggerEntry::operator<<(signed long long t_value) &&
{
  Insert(t_value);
  return std::move(*this);
}

LoggerEntry& LoggerEntry::operator<<(char t_value) &
{
  Insert(t_value);
  return *this;
}

LoggerEntry LoggerEntry::operator<<(char t_value) &&
{
  Insert(t_value);
  return std::move(*this);
}

LoggerEntry& LoggerEntry::operator<<(bool t_value) &
{
  Insert(t_value);
  return *this;
}

LoggerEntry LoggerEntry::operator<<(bool t_value) &&
{
  Insert(t_value);
  return std::move(*this);
}

LoggerEntry& LoggerEntry::operator<<(float t_value) &
{
  Insert(t_value);
  return *this;
}

LoggerEntry LoggerEntry::operator<<(float t_value) &&
{
  Insert(t_value);
  return std::move(*this);
}

LoggerEntry& LoggerEntry::operator<<(double t_value) &
{
  Insert(t_value);
  return *this;
}

LoggerEntry LoggerEntry::operator<<(double t_value) &&
{
  Insert(t_value);
  return std::move(*this);
}

LoggerEntry& LoggerEntry::operator<<(long double t_value) &
{
  Insert(t_value);
  return *this;
}

LoggerEntry LoggerEntry::operator<<(long double t_value) &&
{
  Insert(t_value);
  return std::move(*this);
}

LoggerEntry& LoggerEntry::operator<<(char const* t_szValue) &
{
  Insert(std::string_view(t_szValue));
  return *this;
}

LoggerEntry LoggerEntry::operator<<(char const* t_szValue) &&
{
  Insert(std::string_view(t_szValue));
  return std::move(*this);
}

LoggerEntry& LoggerEntry::operator<<(std::string const& t_value) &
{
  Insert(t_value);
  return *this;
}

LoggerEntry LoggerEntry::operator<<(std::string const& t_value) &&
{
  Insert(t_value);
  return std::move(*this);
}

LoggerEntry& LoggerEntry::operator<<(std::string_view t_value) &
{
  Insert(t_value);
  return *this;
}

LoggerEntry LoggerEntry::operator<<(std::string_view t_value) &&
{
  Insert(t_value);
  return std::move(*this);
}

LoggerEntry& LoggerEntry::operator<<(void const* t_pValue) &
{
  Insert(t_pValue);
  return *this;
}

LoggerEntry LoggerEntry::operator<<(void const* t_pValue) &&
{
  Insert(t_pValue);
  return std::move(*this);
}

void LoggerEntry::Insert(char const* t_szFormatString, std::va_list t_formatArgs)
{
  if (m_pPrivate && m_pPrivate->pOwner)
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

void LoggerEntry::Insert(CustomInserter t_fnInserter, void const* t_pInserterState)
{
  if (m_pPrivate && m_pPrivate->pOwner)
  {
    t_fnInserter(m_pPrivate->buffer, t_pInserterState);
  }
}

template<typename T>
void LoggerEntry::Insert(T const& t_value)
{
  if (m_pPrivate && m_pPrivate->pOwner)
  {
    m_pPrivate->buffer << t_value;
  }
}

LoggerIndentScope::LoggerIndentScope(Logger& t_logger, std::size_t t_indentLevel) :
  m_logger(t_logger),
  m_indentLevel(t_indentLevel)
{
  m_logger.AddIndent(m_indentLevel);
}

LoggerIndentScope::~LoggerIndentScope()
{
  m_logger.RemoveIndent(m_indentLevel);
}

}
