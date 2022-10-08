//!
//! @file   LogDevice.cc
//! @author KanjiMachine
//! @brief  Logging abstraction for unit tests.
//!

#include "LogDevice.h"

// C++
#include <cstdio>
#include <cstring>
#include <iomanip>

namespace km::test
{
ILogDevice::~ILogDevice()
{
}

Logger::Logger(ILogDevice* t_pLogDevice) :
  m_pLogDevice(t_pLogDevice),
  m_indentLevel(0)
{
}

Logger::~Logger()
{
}

void Logger::Log(std::string_view t_message) const
{
  Log() << t_message;
}

LoggerEntry Logger::Log() const
{
  return LoggerEntry(m_pLogDevice, m_indentLevel);
}

void Logger::AddIndent(std::size_t t_indentLevel)
{
  m_indentLevel += t_indentLevel;
}

void Logger::RemoveIndent(std::size_t t_indentLevel)
{
  m_indentLevel -= t_indentLevel;
}

Logger::IndentScope::IndentScope(Logger& t_logger, std::size_t t_indentLevel) :
  m_logger(t_logger),
  m_indentLevel(t_indentLevel)
{
  m_logger.AddIndent(m_indentLevel);
}

Logger::IndentScope::~IndentScope()
{
  m_logger.RemoveIndent(m_indentLevel);
}

LoggerEntry::LoggerEntry(ILogDevice* t_pOwner, std::size_t t_indentLevel) :
  m_pOwner(t_pOwner),
  m_pContent()
{
  m_pContent = std::make_unique<std::stringstream>();
  if (t_indentLevel > 0)
  {
    *m_pContent << std::setw(t_indentLevel * 2) << std::setfill(' ') << "";
  }
}

LoggerEntry::LoggerEntry(LoggerEntry&& t_other) noexcept :
  m_pOwner(std::exchange(t_other.m_pOwner, nullptr)),
  m_pContent(std::move(t_other.m_pContent))
{
}

LoggerEntry::~LoggerEntry()
{
  if (m_pOwner && m_pContent)
  {
    m_pOwner->Log(m_pContent->str());
  }
}

LoggerEntry& LoggerEntry::operator=(LoggerEntry&& t_other) noexcept
{
  if (this != &t_other)
  {
    m_pOwner = std::exchange(t_other.m_pOwner, nullptr);
    m_pContent = std::move(t_other.m_pContent);
  }

  return *this;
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

LoggerEntry& LoggerEntry::operator<<(uint8_t t_value) &
{
  Insert(t_value);
  return *this;
}

LoggerEntry LoggerEntry::operator<<(uint8_t t_value) &&
{
  Insert(t_value);
  return std::move(*this);
}

LoggerEntry& LoggerEntry::operator<<(uint16_t t_value) &
{
  Insert(t_value);
  return *this;
}

LoggerEntry LoggerEntry::operator<<(uint16_t t_value) &&
{
  Insert(t_value);
  return std::move(*this);
}

LoggerEntry& LoggerEntry::operator<<(uint32_t t_value) &
{
  Insert(t_value);
  return *this;
}

LoggerEntry LoggerEntry::operator<<(uint32_t t_value) &&
{
  Insert(t_value);
  return std::move(*this);
}

LoggerEntry& LoggerEntry::operator<<(uint64_t t_value) &
{
  Insert(t_value);
  return *this;
}

LoggerEntry LoggerEntry::operator<<(uint64_t t_value) &&
{
  Insert(t_value);
  return std::move(*this);
}

LoggerEntry& LoggerEntry::operator<<(int8_t t_value) &
{
  Insert(t_value);
  return *this;
}

LoggerEntry LoggerEntry::operator<<(int8_t t_value) &&
{
  Insert(t_value);
  return std::move(*this);
}

LoggerEntry& LoggerEntry::operator<<(int16_t t_value) &
{
  Insert(t_value);
  return *this;
}

LoggerEntry LoggerEntry::operator<<(int16_t t_value) &&
{
  Insert(t_value);
  return std::move(*this);
}

LoggerEntry& LoggerEntry::operator<<(int32_t t_value) &
{
  Insert(t_value);
  return *this;
}

LoggerEntry LoggerEntry::operator<<(int32_t t_value) &&
{
  Insert(t_value);
  return std::move(*this);
}

LoggerEntry& LoggerEntry::operator<<(int64_t t_value) &
{
  Insert(t_value);
  return *this;
}

LoggerEntry LoggerEntry::operator<<(int64_t t_value) &&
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

LoggerEntry& LoggerEntry::operator<<(IosBaseManipulator t_fnManipulator) &
{
  Insert(t_fnManipulator);
  return *this;
}

LoggerEntry LoggerEntry::operator<<(IosBaseManipulator t_fnManipulator) &&
{
  Insert(t_fnManipulator);
  return std::move(*this);
}

LoggerEntry& LoggerEntry::operator<<(IosManipulator t_fnManipulator) &
{
  Insert(t_fnManipulator);
  return *this;
}

LoggerEntry LoggerEntry::operator<<(IosManipulator t_fnManipulator) &&
{
  Insert(t_fnManipulator);
  return std::move(*this);
}

LoggerEntry& LoggerEntry::operator<<(OStreamManipulator t_fnManipulator) &
{
  Insert(t_fnManipulator);
  return *this;
}

LoggerEntry LoggerEntry::operator<<(OStreamManipulator t_fnManipulator) &&
{
  Insert(t_fnManipulator);
  return std::move(*this);
}

void LoggerEntry::Insert(char const* t_szFormatString, std::va_list t_formatArgs)
{
  if (m_pOwner && m_pContent)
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

      m_pContent->write(pBuffer.get(), count);
    }
  }
}

template<typename T>
void LoggerEntry::Insert(T const& t_value)
{
  if (m_pOwner && m_pContent)
  {
    (*m_pContent) << t_value;
  }
}
}
