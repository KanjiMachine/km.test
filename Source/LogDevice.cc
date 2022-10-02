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

Logger::Entry Logger::Log() const
{
  return Entry(m_pLogDevice, m_indentLevel);
}

Logger::IndentScope::IndentScope(Logger& t_logger, size_t t_indentLevel) :
  m_logger(t_logger),
  m_indentLevel(t_indentLevel)
{
  m_logger.m_indentLevel += m_indentLevel;
}

Logger::IndentScope::~IndentScope()
{
  m_logger.m_indentLevel -= m_indentLevel;
}

Logger::Entry::Entry(ILogDevice* t_pOwner, size_t t_indentLevel) :
  m_pOwner(t_pOwner),
  m_pContent()
{
  m_pContent = std::make_unique<std::stringstream>();
  if (t_indentLevel > 0)
  {
    *m_pContent << std::setw(t_indentLevel * 2) << std::setfill(' ') << "";
  }
}

Logger::Entry::Entry(Entry&& t_other) noexcept :
  m_pOwner(std::exchange(t_other.m_pOwner, nullptr)),
  m_pContent(std::move(t_other.m_pContent))
{
}

Logger::Entry::~Entry()
{
  if (m_pOwner && m_pContent)
  {
    m_pOwner->Log(m_pContent->str());
  }
}

Logger::Entry& Logger::Entry::operator=(Entry&& t_other) noexcept
{
  if (this != &t_other)
  {
    m_pOwner = std::exchange(t_other.m_pOwner, nullptr);
    m_pContent = std::move(t_other.m_pContent);
  }

  return *this;
}

Logger::Entry& Logger::Entry::operator()(const char* t_szFormat, ...) &
{
  std::va_list args;
  va_start(args, t_szFormat);
  Insert(t_szFormat, args);
  va_end(args);
  return *this;
}

Logger::Entry Logger::Entry::operator()(const char* t_szFormat, ...) &&
{
  std::va_list args;
  va_start(args, t_szFormat);
  Insert(t_szFormat, args);
  va_end(args);
  return std::move(*this);
}

Logger::Entry& Logger::Entry::operator<<(bool t_value) &
{
  Insert(t_value);
  return *this;
}

Logger::Entry Logger::Entry::operator<<(bool t_value) &&
{
  Insert(t_value);
  return std::move(*this);
}

Logger::Entry& Logger::Entry::operator<<(uint8_t t_value) &
{
  Insert(t_value);
  return *this;
}

Logger::Entry Logger::Entry::operator<<(uint8_t t_value) &&
{
  Insert(t_value);
  return std::move(*this);
}

Logger::Entry& Logger::Entry::operator<<(uint16_t t_value) &
{
  Insert(t_value);
  return *this;
}

Logger::Entry Logger::Entry::operator<<(uint16_t t_value) &&
{
  Insert(t_value);
  return std::move(*this);
}

Logger::Entry& Logger::Entry::operator<<(uint32_t t_value) &
{
  Insert(t_value);
  return *this;
}

Logger::Entry Logger::Entry::operator<<(uint32_t t_value) &&
{
  Insert(t_value);
  return std::move(*this);
}

Logger::Entry& Logger::Entry::operator<<(uint64_t t_value) &
{
  Insert(t_value);
  return *this;
}

Logger::Entry Logger::Entry::operator<<(uint64_t t_value) &&
{
  Insert(t_value);
  return std::move(*this);
}

Logger::Entry& Logger::Entry::operator<<(int8_t t_value) &
{
  Insert(t_value);
  return *this;
}

Logger::Entry Logger::Entry::operator<<(int8_t t_value) &&
{
  Insert(t_value);
  return std::move(*this);
}

Logger::Entry& Logger::Entry::operator<<(int16_t t_value) &
{
  Insert(t_value);
  return *this;
}

Logger::Entry Logger::Entry::operator<<(int16_t t_value) &&
{
  Insert(t_value);
  return std::move(*this);
}

Logger::Entry& Logger::Entry::operator<<(int32_t t_value) &
{
  Insert(t_value);
  return *this;
}

Logger::Entry Logger::Entry::operator<<(int32_t t_value) &&
{
  Insert(t_value);
  return std::move(*this);
}

Logger::Entry& Logger::Entry::operator<<(int64_t t_value) &
{
  Insert(t_value);
  return *this;
}

Logger::Entry Logger::Entry::operator<<(int64_t t_value) &&
{
  Insert(t_value);
  return std::move(*this);
}

Logger::Entry& Logger::Entry::operator<<(float t_value) &
{
  Insert(t_value);
  return *this;
}

Logger::Entry Logger::Entry::operator<<(float t_value) &&
{
  Insert(t_value);
  return std::move(*this);
}

Logger::Entry& Logger::Entry::operator<<(double t_value) &
{
  Insert(t_value);
  return *this;
}

Logger::Entry Logger::Entry::operator<<(double t_value) &&
{
  Insert(t_value);
  return std::move(*this);
}

Logger::Entry& Logger::Entry::operator<<(char t_value) &
{
  Insert(t_value);
  return *this;
}

Logger::Entry Logger::Entry::operator<<(char t_value) &&
{
  Insert(t_value);
  return std::move(*this);
}

Logger::Entry& Logger::Entry::operator<<(const char* t_szValue) &
{
  Insert(std::string_view(t_szValue));
  return *this;
}

Logger::Entry Logger::Entry::operator<<(const char* t_szValue) &&
{
  Insert(std::string_view(t_szValue));
  return std::move(*this);
}

Logger::Entry& Logger::Entry::operator<<(const std::string& t_value) &
{
  Insert(t_value);
  return *this;
}

Logger::Entry Logger::Entry::operator<<(const std::string& t_value) &&
{
  Insert(t_value);
  return std::move(*this);
}

Logger::Entry& Logger::Entry::operator<<(std::string_view t_value) &
{
  Insert(t_value);
  return *this;
}

Logger::Entry Logger::Entry::operator<<(std::string_view t_value) &&
{
  Insert(t_value);
  return std::move(*this);
}

Logger::Entry& Logger::Entry::operator<<(const void* t_pValue) &
{
  Insert(t_pValue);
  return *this;
}

Logger::Entry Logger::Entry::operator<<(const void* t_pValue) &&
{
  Insert(t_pValue);
  return std::move(*this);
}

Logger::Entry& Logger::Entry::operator<<(IosBaseManipulator t_fnManipulator) &
{
  Insert(t_fnManipulator);
  return *this;
}

Logger::Entry Logger::Entry::operator<<(IosBaseManipulator t_fnManipulator) &&
{
  Insert(t_fnManipulator);
  return std::move(*this);
}

Logger::Entry& Logger::Entry::operator<<(IosManipulator t_fnManipulator)&
{
  Insert(t_fnManipulator);
  return *this;
}

Logger::Entry Logger::Entry::operator<<(IosManipulator t_fnManipulator)&&
{
  Insert(t_fnManipulator);
  return std::move(*this);
}

Logger::Entry& Logger::Entry::operator<<(OStreamManipulator t_fnManipulator)&
{
  Insert(t_fnManipulator);
  return *this;
}

Logger::Entry Logger::Entry::operator<<(OStreamManipulator t_fnManipulator)&&
{
  Insert(t_fnManipulator);
  return std::move(*this);
}

void Logger::Entry::Insert(const char* t_szFormat, std::va_list t_args)
{
  if (m_pOwner && m_pContent)
  {
    std::va_list args;

    va_copy(args, t_args);
    const int count = std::vsnprintf(nullptr, 0, t_szFormat, args);
    va_end(args);

    if (count > 0)
    {
      const size_t bufferSize = size_t(count) + 1;
      std::unique_ptr<char[]> pBuffer = std::make_unique<char[]>(bufferSize);

      va_copy(args, t_args);
      std::vsnprintf(pBuffer.get(), bufferSize, t_szFormat, args);
      va_end(args);

      m_pContent->write(pBuffer.get(), count);
    }
  }
}

template<typename T>
void Logger::Entry::Insert(const T& t_value)
{
  if (m_pOwner && m_pContent)
  {
    (*m_pContent) << t_value;
  }
}
}
