//!
//! @file   KM/Test/Logger.h
//! @author KanjiMachine
//! @brief  Object that sends log messages to a log device.
//!

#pragma once

// C++
#include <cstdarg>
#include <cstddef>
#include <ostream>
#include <string>
#include <string_view>

namespace km::test
{
struct ILogDevice;
class LoggerEntry;
}

namespace km::test
{
//! @brief Object that sends log messages to a log device.
class KM_TEST_API Logger
{
public:
  explicit Logger(ILogDevice* t_pLogDevice);
  virtual ~Logger();

  //! @brief Generate a log entry to send to a log device.
  //! @return A log entry object to be used to format the log message.
  LoggerEntry Log() const;

  //! @brief Increase the log message indentation level.
  void AddIndent(std::size_t t_indentLevel);

  //! @brief Decrease the log message indentation level.
  void RemoveIndent(std::size_t t_indentLevel);

private:
  //! @brief The log device.
  ILogDevice* m_pLogDevice;
  //! @brief The current indentation level.
  std::size_t m_indentLevel;
};

//! @brief RAII object that represents a log entry.
//! When a LoggerEntry object is destroyed, the generated message will be sent to the log device.
class KM_TEST_API LoggerEntry
{
  struct Private;

  using CustomInserter = void(*)(std::ostream&, void const*);

public:
  explicit LoggerEntry(ILogDevice* t_pOwner);
  LoggerEntry(LoggerEntry const& t_other) = delete;
  LoggerEntry(LoggerEntry&& t_other) noexcept;
  ~LoggerEntry();

  LoggerEntry& operator=(LoggerEntry t_other);

  void Swap(LoggerEntry& t_other) noexcept;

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

  //! Insert an uint8_t value in the log entry.
  //! @param t_value The value to insert.
  LoggerEntry& operator<<(unsigned int t_value) &;
  LoggerEntry operator<<(unsigned int t_value) &&;

  //! Insert an uint8_t value in the log entry.
  //! @param t_value The value to insert.
  LoggerEntry& operator<<(unsigned char t_value) &;
  LoggerEntry operator<<(unsigned char t_value) &&;

  //! Insert an uint16_t value in the log entry.
  //! @param t_value The value to insert.
  LoggerEntry& operator<<(unsigned short t_value) &;
  LoggerEntry operator<<(unsigned short t_value) &&;

  //! Insert an uint16_t value in the log entry.
  //! @param t_value The value to insert.
  LoggerEntry& operator<<(unsigned long t_value) &;
  LoggerEntry operator<<(unsigned long t_value) &&;

  //! Insert an uint16_t value in the log entry.
  //! @param t_value The value to insert.
  LoggerEntry& operator<<(unsigned long long t_value) &;
  LoggerEntry operator<<(unsigned long long t_value) &&;

  //! Insert an uint8_t value in the log entry.
  //! @param t_value The value to insert.
  LoggerEntry& operator<<(signed int t_value) &;
  LoggerEntry operator<<(signed int t_value) &&;

  //! Insert an uint8_t value in the log entry.
  //! @param t_value The value to insert.
  LoggerEntry& operator<<(signed char t_value) &;
  LoggerEntry operator<<(signed char t_value) &&;

  //! Insert an uint16_t value in the log entry.
  //! @param t_value The value to insert.
  LoggerEntry& operator<<(signed short t_value) &;
  LoggerEntry operator<<(signed short t_value) &&;

  //! Insert an uint16_t value in the log entry.
  //! @param t_value The value to insert.
  LoggerEntry& operator<<(signed long t_value) &;
  LoggerEntry operator<<(signed long t_value) &&;

  //! Insert an uint16_t value in the log entry.
  //! @param t_value The value to insert.
  LoggerEntry& operator<<(signed long long t_value) &;
  LoggerEntry operator<<(signed long long t_value) &&;

  //! Insert an uint8_t value in the log entry.
  //! @param t_value The value to insert.
  LoggerEntry& operator<<(char t_value) &;
  LoggerEntry operator<<(char t_value) &&;

  //! Insert a bool value in the log entry.
  //! @param t_value The value to insert.
  LoggerEntry& operator<<(bool t_value) &;
  LoggerEntry operator<<(bool t_value) &&;

  //! Insert a float value in the log entry.
  //! @param t_value The value to insert.
  LoggerEntry& operator<<(float t_value) &;
  LoggerEntry operator<<(float t_value) &&;

  //! Insert a double value in the log entry.
  //! @param t_value The value to insert.
  LoggerEntry& operator<<(double t_value) &;
  LoggerEntry operator<<(double t_value) &&;

  //! Insert a double value in the log entry.
  //! @param t_value The value to insert.
  LoggerEntry& operator<<(long double t_value) &;
  LoggerEntry operator<<(long double t_value) &&;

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

  //! Insert a custom object (e.g. a manipulator) in the log entry.
  //! @param t_object The custom object to insert.
  template<typename T>
  LoggerEntry& operator<<(T const& t_object) &;
  template<typename T>
  LoggerEntry operator<<(T const& t_object) &&;

private:
  template<typename T>
  CustomInserter MakeInserter();

  void Insert(char const* t_szFormatString, std::va_list t_formatArgs);
  void Insert(CustomInserter t_fnInserter, void const* t_pInserterState);
  template<typename T>
  void Insert(T const& t_value);

private:
  //! @brief pImpl state.
  Private* m_pPrivate;
};

//! @brief RAII object for indenting log messages in a logger.
class KM_TEST_API LoggerIndentScope
{
public:
  explicit LoggerIndentScope(Logger& t_logger, std::size_t t_indentLevel = 1);
  ~LoggerIndentScope();

private:
  //! @brief The logger.
  Logger& m_logger;
  //! @brief The indentation level delta.
  std::size_t m_indentLevel;
};

void swap(LoggerEntry& t_left, LoggerEntry& t_right) noexcept;
}

#include "Logger.inl"
