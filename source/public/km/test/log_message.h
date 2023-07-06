//!
//! @file   km/test/log_message.h
//! @author KanjiMachine
//! @brief  Logging utilities for unit tests.
//!

#pragma once

// KM.Common
#include <KM/StringView.h>

// C++
#include <cstdarg>
#include <cstddef>
#include <ostream>
#include <string>

namespace km::test
{
//! @brief RAII object that represents a log entry.
//! When a LogMessage object is destroyed, the generated message will be sent to the log device.
class KM_TEST_API LogMessage
{
  struct Private;

  using CustomInserter = void(*)(std::ostream&, void const*);

public:
  explicit LogMessage();
  LogMessage(LogMessage const&) = delete;
  LogMessage(LogMessage&& t_other) noexcept;
  ~LogMessage();

  //! @brief Swap this log message object with another object.
  //! @param t_other The log message object to swap with.
  void Swap(LogMessage& t_other) noexcept;

  LogMessage& operator=(LogMessage t_other) noexcept;

  //! Insert formatted text in the log entry.
  //! @param t_szFormatString The format string.
  //! @param ... The format arguments.
  LogMessage& operator()(char const* t_szFormatString, ...) &;
  LogMessage operator()(char const* t_szFormatString, ...) &&;

  //! Insert formatted text in the log entry.
  //! @param t_szFormatString The format string.
  //! @param t_formatArgs The format arguments.
  LogMessage& operator()(char const* t_szFormatString, std::va_list t_formatArgs) &;
  LogMessage operator()(char const* t_szFormatString, std::va_list t_formatArgs) &&;

  //! Insert an uint8_t value in the log entry.
  //! @param t_value The value to insert.
  LogMessage& operator<<(unsigned int t_value) &;
  LogMessage operator<<(unsigned int t_value) &&;

  //! Insert an uint8_t value in the log entry.
  //! @param t_value The value to insert.
  LogMessage& operator<<(unsigned char t_value) &;
  LogMessage operator<<(unsigned char t_value) &&;

  //! Insert an uint16_t value in the log entry.
  //! @param t_value The value to insert.
  LogMessage& operator<<(unsigned short t_value) &;
  LogMessage operator<<(unsigned short t_value) &&;

  //! Insert an uint16_t value in the log entry.
  //! @param t_value The value to insert.
  LogMessage& operator<<(unsigned long t_value) &;
  LogMessage operator<<(unsigned long t_value) &&;

  //! Insert an uint16_t value in the log entry.
  //! @param t_value The value to insert.
  LogMessage& operator<<(unsigned long long t_value) &;
  LogMessage operator<<(unsigned long long t_value) &&;

  //! Insert an uint8_t value in the log entry.
  //! @param t_value The value to insert.
  LogMessage& operator<<(signed int t_value) &;
  LogMessage operator<<(signed int t_value) &&;

  //! Insert an uint8_t value in the log entry.
  //! @param t_value The value to insert.
  LogMessage& operator<<(signed char t_value) &;
  LogMessage operator<<(signed char t_value) &&;

  //! Insert an uint16_t value in the log entry.
  //! @param t_value The value to insert.
  LogMessage& operator<<(signed short t_value) &;
  LogMessage operator<<(signed short t_value) &&;

  //! Insert an uint16_t value in the log entry.
  //! @param t_value The value to insert.
  LogMessage& operator<<(signed long t_value) &;
  LogMessage operator<<(signed long t_value) &&;

  //! Insert an uint16_t value in the log entry.
  //! @param t_value The value to insert.
  LogMessage& operator<<(signed long long t_value) &;
  LogMessage operator<<(signed long long t_value) &&;

  //! Insert an uint8_t value in the log entry.
  //! @param t_value The value to insert.
  LogMessage& operator<<(char t_value) &;
  LogMessage operator<<(char t_value) &&;

  //! Insert a bool value in the log entry.
  //! @param t_value The value to insert.
  LogMessage& operator<<(bool t_value) &;
  LogMessage operator<<(bool t_value) &&;

  //! Insert a float value in the log entry.
  //! @param t_value The value to insert.
  LogMessage& operator<<(float t_value) &;
  LogMessage operator<<(float t_value) &&;

  //! Insert a double value in the log entry.
  //! @param t_value The value to insert.
  LogMessage& operator<<(double t_value) &;
  LogMessage operator<<(double t_value) &&;

  //! Insert a double value in the log entry.
  //! @param t_value The value to insert.
  LogMessage& operator<<(long double t_value) &;
  LogMessage operator<<(long double t_value) &&;

  //! Insert a C-style string in the log entry.
  //! @param t_szValue The value to insert.
  LogMessage& operator<<(char const* t_szValue) &;
  LogMessage operator<<(char const* t_szValue) &&;

  //! Insert a std::string in the log entry.
  //! @param t_value The value to insert.
  LogMessage& operator<<(std::string const& t_value) &;
  LogMessage operator<<(std::string const& t_value) &&;

  //! Insert a km::StringView in the log entry.
  //! @param t_value The value to insert.
  LogMessage& operator<<(StringView t_value) &;
  LogMessage operator<<(StringView t_value) &&;

  //! Insert a km::ConstStringView in the log entry.
  //! @param t_value The value to insert.
  LogMessage& operator<<(ConstStringView t_value) &;
  LogMessage operator<<(ConstStringView t_value) &&;

  //! Insert a pointer in the log entry.
  //! @param t_pValue The value to insert.
  LogMessage& operator<<(void const* t_pValue) &;
  LogMessage operator<<(void const* t_pValue) &&;

  //! Insert a custom object (e.g. a manipulator) in the log entry.
  //! @param t_object The custom object to insert.
  template<typename T>
  LogMessage& operator<<(T const& t_object) &;
  template<typename T>
  LogMessage operator<<(T const& t_object) &&;

private:
  void Insert(char const* t_szFormatString, std::va_list t_formatArgs);
  void Insert(CustomInserter t_fnInserter, void const* t_pInserterState);
  template<typename T>
  void Insert(T const& t_value);

private:
  //! @brief pImpl state.
  Private* m_pPrivate;
};

//! @brief RAII object for indenting log messages during a test.
class KM_TEST_API LogIndent
{
public:
  explicit LogIndent(std::size_t t_indentLevel = 1);
  ~LogIndent();

private:
  std::size_t m_indentLevel;
};

void swap(LogMessage& t_left, LogMessage& t_right) noexcept;
}

#include "log_message.inl"
