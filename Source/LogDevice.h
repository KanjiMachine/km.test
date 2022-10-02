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

class KM_TEST_API Logger
{
public:
  class IndentScope;
  class Entry;

public:
  Logger(ILogDevice* t_pLogDevice);
  virtual ~Logger();

  void Log(std::string_view t_message) const;
  Entry Log() const;

private:
  ILogDevice* m_pLogDevice;
  size_t m_indentLevel;
};

//! @brief RAII object for indenting log messages in a logger.
class KM_TEST_API Logger::IndentScope
{
public:
  IndentScope(Logger& t_logger, size_t t_indentLevel = 1);
  ~IndentScope();

private:
  Logger& m_logger;
  size_t m_indentLevel;
};

//! @brief Class representing a log entry.
//! Use this class to push log entries into log devices.
class KM_TEST_API Logger::Entry
{
public:
  using IosBaseManipulator = std::ios_base&(*)(std::ios_base&);
  using IosManipulator = std::ios&(*)(std::ios&);
  using OStreamManipulator = std::ostream&(*)(std::ostream&);

public:
  Entry(ILogDevice* t_pOwner, size_t t_indentLevel = 0);
  Entry(const Entry& t_other) = delete;
  Entry(Entry&& t_other) noexcept;
  ~Entry();

  Entry& operator=(const Entry& t_other) = delete;
  Entry& operator=(Entry&& t_other) noexcept;

  //! Insert formatted text in the log entry.
  //! @param t_szFormat The format string.
  Entry& operator()(const char* t_szFormat, ...) &;
  Entry operator()(const char* t_szFormat, ...) &&;

  //! Insert a bool value in the log entry.
  //! @param t_value The value to insert.
  Entry& operator<<(bool t_value) &;
  Entry operator<<(bool t_value) &&;

  //! Insert an uint8_t value in the log entry.
  //! @param t_value The value to insert.
  Entry& operator<<(uint8_t t_value) &;
  Entry operator<<(uint8_t t_value) &&;

  //! Insert an uint16_t value in the log entry.
  //! @param t_value The value to insert.
  Entry& operator<<(uint16_t t_value) &;
  Entry operator<<(uint16_t t_value) &&;

  //! Insert an uint32_t value in the log entry.
  //! @param t_value The value to insert.
  Entry& operator<<(uint32_t t_value) &;
  Entry operator<<(uint32_t t_value) &&;

  //! Insert an uint64_t value in the log entry.
  //! @param t_value The value to insert.
  Entry& operator<<(uint64_t t_value) &;
  Entry operator<<(uint64_t t_value) &&;

  //! Insert an int8_t value in the log entry.
  //! @param t_value The value to insert.
  Entry& operator<<(int8_t t_value) &;
  Entry operator<<(int8_t t_value) &&;

  //! Insert an int16_t value in the log entry.
  //! @param t_value The value to insert.
  Entry& operator<<(int16_t t_value) &;
  Entry operator<<(int16_t t_value) &&;

  //! Insert an int32_t value in the log entry.
  //! @param t_value The value to insert.
  Entry& operator<<(int32_t t_value) &;
  Entry operator<<(int32_t t_value) &&;

  //! Insert an int64_t value in the log entry.
  //! @param t_value The value to insert.
  Entry& operator<<(int64_t t_value) &;
  Entry operator<<(int64_t t_value) &&;

  //! Insert a float value in the log entry.
  //! @param t_value The value to insert.
  Entry& operator<<(float t_value) &;
  Entry operator<<(float t_value) &&;

  //! Insert a double value in the log entry.
  //! @param t_value The value to insert.
  Entry& operator<<(double t_value) &;
  Entry operator<<(double t_value) &&;

  //! Insert a char in the log entry.
  //! @param t_value The value to insert.
  Entry& operator<<(char t_value) &;
  Entry operator<<(char t_value) &&;

  //! Insert a C-style string in the log entry.
  //! @param t_szValue The value to insert.
  Entry& operator<<(const char* t_szValue) &;
  Entry operator<<(const char* t_szValue) &&;

  //! Insert a std::string in the log entry.
  //! @param t_value The value to insert.
  Entry& operator<<(const std::string& t_value) &;
  Entry operator<<(const std::string& t_value) &&;

  //! Insert a std::string_view in the log entry.
  //! @param t_value The value to insert.
  Entry& operator<<(std::string_view t_value) &;
  Entry operator<<(std::string_view t_value) &&;

  //! Insert a pointer in the log entry.
  //! @param t_pValue The value to insert.
  Entry& operator<<(const void* t_pValue) &;
  Entry operator<<(const void* t_pValue) &&;

  //! Insert a manipulator in the internal string stream.
  //! @param t_fnManipulator The manipulator to insert.
  Entry& operator<<(IosBaseManipulator t_fnManipulator) &;
  Entry operator<<(IosBaseManipulator t_fnManipulator) &&;

  //! Insert a manipulator in the internal string stream.
  //! @param t_fnManipulator The manipulator to insert.
  Entry& operator<<(IosManipulator t_fnManipulator)&;
  Entry operator<<(IosManipulator t_fnManipulator)&&;

  //! Insert a manipulator in the internal string stream.
  //! @param t_fnManipulator The manipulator to insert.
  Entry& operator<<(OStreamManipulator t_fnManipulator)&;
  Entry operator<<(OStreamManipulator t_fnManipulator)&&;

private:
  void Insert(const char* t_szFormat, std::va_list t_args);
  template<typename T>
  void Insert(const T& t_value);

private:
  ILogDevice* m_pOwner;
  std::unique_ptr<std::stringstream> m_pContent;
};
}
