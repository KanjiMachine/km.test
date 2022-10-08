//!
//! @file   LogDevice.h
//! @author KanjiMachine
//! @brief  Logging abstraction for unit tests.
//!

#pragma once

// C++
#include <cstdarg>
#include <sstream>
#include <string>
#include <string_view>
#include <memory>

namespace km::test
{
//! Interface for log devices.
struct KM_TEST_API ILogDevice
{
  virtual ~ILogDevice();

  virtual void Log(std::string_view t_message) = 0;
};

//! @brief Class representing a log entry.
//! Use this class to push log entries into log devices.
class KM_TEST_API LoggerEntry
{
public:
  using IosBaseManipulator = std::ios_base&(*)(std::ios_base&);
  using IosManipulator = std::ios&(*)(std::ios&);
  using OStreamManipulator = std::ostream&(*)(std::ostream&);

public:
  explicit LoggerEntry(ILogDevice* t_pOwner, std::size_t t_indentLevel = 0);
  LoggerEntry(LoggerEntry const& t_other) = delete;
  LoggerEntry(LoggerEntry&& t_other) noexcept;
  ~LoggerEntry();

  LoggerEntry& operator=(LoggerEntry& t_other) = delete;
  LoggerEntry& operator=(LoggerEntry&& t_other) noexcept;

  //! Insert formatted text in the log entry.
  //! @param t_szFormatString The format string.
  //! @param ... The format arguments.
  LoggerEntry& operator()(char const* t_szFormatString, ...) &;
  LoggerEntry operator()(char const* t_szFormatString, ...) &&;

  //! Insert formatted text in the log entry.
  //! @param t_szFormatString The format string.
  //! @param t_formatArgs The format arguments.
  LoggerEntry& operator()(char const* t_szFormatString, std::va_list t_formatArgs) &;
  LoggerEntry operator()(char const* t_szFormatString, std::va_list t_formatArgs) &&;

  //! Insert a bool value in the log entry.
  //! @param t_value The value to insert.
  LoggerEntry& operator<<(bool t_value) &;
  LoggerEntry operator<<(bool t_value) &&;

  //! Insert an uint8_t value in the log entry.
  //! @param t_value The value to insert.
  LoggerEntry& operator<<(uint8_t t_value) &;
  LoggerEntry operator<<(uint8_t t_value) &&;

  //! Insert an uint16_t value in the log entry.
  //! @param t_value The value to insert.
  LoggerEntry& operator<<(uint16_t t_value) &;
  LoggerEntry operator<<(uint16_t t_value) &&;

  //! Insert an uint32_t value in the log entry.
  //! @param t_value The value to insert.
  LoggerEntry& operator<<(uint32_t t_value) &;
  LoggerEntry operator<<(uint32_t t_value) &&;

  //! Insert an uint64_t value in the log entry.
  //! @param t_value The value to insert.
  LoggerEntry& operator<<(uint64_t t_value) &;
  LoggerEntry operator<<(uint64_t t_value) &&;

  //! Insert an int8_t value in the log entry.
  //! @param t_value The value to insert.
  LoggerEntry& operator<<(int8_t t_value) &;
  LoggerEntry operator<<(int8_t t_value) &&;

  //! Insert an int16_t value in the log entry.
  //! @param t_value The value to insert.
  LoggerEntry& operator<<(int16_t t_value) &;
  LoggerEntry operator<<(int16_t t_value) &&;

  //! Insert an int32_t value in the log entry.
  //! @param t_value The value to insert.
  LoggerEntry& operator<<(int32_t t_value) &;
  LoggerEntry operator<<(int32_t t_value) &&;

  //! Insert an int64_t value in the log entry.
  //! @param t_value The value to insert.
  LoggerEntry& operator<<(int64_t t_value) &;
  LoggerEntry operator<<(int64_t t_value) &&;

  //! Insert a float value in the log entry.
  //! @param t_value The value to insert.
  LoggerEntry& operator<<(float t_value) &;
  LoggerEntry operator<<(float t_value) &&;

  //! Insert a double value in the log entry.
  //! @param t_value The value to insert.
  LoggerEntry& operator<<(double t_value) &;
  LoggerEntry operator<<(double t_value) &&;

  //! Insert a char in the log entry.
  //! @param t_value The value to insert.
  LoggerEntry& operator<<(char t_value) &;
  LoggerEntry operator<<(char t_value) &&;

  //! Insert a C-style string in the log entry.
  //! @param t_szValue The value to insert.
  LoggerEntry& operator<<(char const* t_szValue) &;
  LoggerEntry operator<<(char const* t_szValue) &&;

  //! Insert a std::string in the log entry.
  //! @param t_value The value to insert.
  LoggerEntry& operator<<(std::string const& t_value) &;
  LoggerEntry operator<<(std::string const& t_value) &&;

  //! Insert a std::string_view in the log entry.
  //! @param t_value The value to insert.
  LoggerEntry& operator<<(std::string_view t_value) &;
  LoggerEntry operator<<(std::string_view t_value) &&;

  //! Insert a pointer in the log entry.
  //! @param t_pValue The value to insert.
  LoggerEntry& operator<<(void const* t_pValue) &;
  LoggerEntry operator<<(void const* t_pValue) &&;

  //! Insert a manipulator in the internal string stream.
  //! @param t_fnManipulator The manipulator to insert.
  LoggerEntry& operator<<(IosBaseManipulator t_fnManipulator) &;
  LoggerEntry operator<<(IosBaseManipulator t_fnManipulator) &&;

  //! Insert a manipulator in the internal string stream.
  //! @param t_fnManipulator The manipulator to insert.
  LoggerEntry& operator<<(IosManipulator t_fnManipulator) &;
  LoggerEntry operator<<(IosManipulator t_fnManipulator) &&;

  //! Insert a manipulator in the internal string stream.
  //! @param t_fnManipulator The manipulator to insert.
  LoggerEntry& operator<<(OStreamManipulator t_fnManipulator) &;
  LoggerEntry operator<<(OStreamManipulator t_fnManipulator) &&;

private:
  void Insert(char const* t_szFormatString, std::va_list t_formatArgs);

  template<typename T>
  void Insert(T const& t_value);

private:
  ILogDevice* m_pOwner;
  std::unique_ptr<std::stringstream> m_pContent;
};

class KM_TEST_API Logger
{
public:
  class IndentScope;

public:
  explicit Logger(ILogDevice* t_pLogDevice);
  virtual ~Logger();

  void        Log(std::string_view t_message) const;
  LoggerEntry Log() const;

  void AddIndent(std::size_t t_indentLevel);
  void RemoveIndent(std::size_t t_indentLevel);

private:
  ILogDevice* m_pLogDevice;
  std::size_t m_indentLevel;
};

//! @brief RAII object for indenting log messages in a logger.
class KM_TEST_API Logger::IndentScope
{
public:
  explicit IndentScope(Logger& t_logger, std::size_t t_indentLevel = 1);
  ~IndentScope();

private:
  Logger&     m_logger;
  std::size_t m_indentLevel;
};
}
