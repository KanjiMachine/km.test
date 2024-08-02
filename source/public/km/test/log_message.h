//!
//! \file   km/test/log_message.h
//! \author KanjiMachine
//! \brief  Logging utilities for unit tests.
//!

#pragma once

// C++
#include <cstdarg>
#include <cstddef>
#include <ostream>
#include <string>

// km.common
#include <km/string_view.h>

namespace km::test
{

//! \brief RAII object that represents a log entry.
//! \details When a log_message object is destroyed, the generated message will be sent to the log device.
class KM_TEST_API log_message
{
	struct state;

	using custom_inserter = void(*)(std::ostream&, void const*);

public:
	explicit log_message();
	log_message(log_message const&) = delete;
	log_message(log_message&& t_other) noexcept;
	~log_message();

	//! \brief Swap this log message object with another object.
	//! \param t_other The log message object to swap with.
	void swap(log_message& t_other) noexcept;

	log_message& operator=(log_message t_other) noexcept;

	//! \brief Insert formatted text in the log entry.
	//! \param t_string The format string.
	//! \param ... The format arguments.
	log_message& operator()(char const* t_string, ...) &;
	log_message operator()(char const* t_string, ...) &&;

	//! \brief Insert formatted text in the log entry.
	//! \param t_string The format string.
	//! \param t_args The format arguments.
	log_message& operator()(char const* t_string, std::va_list t_args) &;
	log_message operator()(char const* t_string, std::va_list t_args) &&;

	//! \brief Insert an uint8_t value in the log entry.
	//! \param t_value The value to insert.
	log_message& operator<<(unsigned int t_value) &;
	log_message operator<<(unsigned int t_value) &&;

	//! \brief Insert an uint8_t value in the log entry.
	//! \param t_value The value to insert.
	log_message& operator<<(unsigned char t_value) &;
	log_message operator<<(unsigned char t_value) &&;

	//! \brief Insert an uint16_t value in the log entry.
	//! \param t_value The value to insert.
	log_message& operator<<(unsigned short t_value) &;
	log_message operator<<(unsigned short t_value) &&;

	//! \brief Insert an uint16_t value in the log entry.
	//! \param t_value The value to insert.
	log_message& operator<<(unsigned long t_value) &;
	log_message operator<<(unsigned long t_value) &&;

	//! \brief Insert an uint16_t value in the log entry.
	//! \param t_value The value to insert.
	log_message& operator<<(unsigned long long t_value) &;
	log_message operator<<(unsigned long long t_value) &&;

	//! \brief Insert an uint8_t value in the log entry.
	//! \param t_value The value to insert.
	log_message& operator<<(signed int t_value) &;
	log_message operator<<(signed int t_value) &&;

	//! \brief Insert an uint8_t value in the log entry.
	//! \param t_value The value to insert.
	log_message& operator<<(signed char t_value) &;
	log_message operator<<(signed char t_value) &&;

	//! \brief Insert an uint16_t value in the log entry.
	//! \param t_value The value to insert.
	log_message& operator<<(signed short t_value) &;
	log_message operator<<(signed short t_value) &&;

	//! \brief Insert an uint16_t value in the log entry.
	//! \param t_value The value to insert.
	log_message& operator<<(signed long t_value) &;
	log_message operator<<(signed long t_value) &&;

	//! \brief Insert an uint16_t value in the log entry.
	//! \param t_value The value to insert.
	log_message& operator<<(signed long long t_value) &;
	log_message operator<<(signed long long t_value) &&;

	//! \brief Insert an uint8_t value in the log entry.
	//! \param t_value The value to insert.
	log_message& operator<<(char t_value) &;
	log_message operator<<(char t_value) &&;

	//! \brief Insert a bool value in the log entry.
	//! \param t_value The value to insert.
	log_message& operator<<(bool t_value) &;
	log_message operator<<(bool t_value) &&;

	//! \brief Insert a float value in the log entry.
	//! \param t_value The value to insert.
	log_message& operator<<(float t_value) &;
	log_message operator<<(float t_value) &&;

	//! \brief Insert a double value in the log entry.
	//! \param t_value The value to insert.
	log_message& operator<<(double t_value) &;
	log_message operator<<(double t_value) &&;

	//! \brief Insert a double value in the log entry.
	//! \param t_value The value to insert.
	log_message& operator<<(long double t_value) &;
	log_message operator<<(long double t_value) &&;

	//! \brief Insert a C-style string in the log entry.
	//! \param t_value The value to insert.
	log_message& operator<<(char const* t_value) &;
	log_message operator<<(char const* t_value) &&;

	//! \brief Insert a std::string in the log entry.
	//! \param t_value The value to insert.
	log_message& operator<<(std::string const& t_value) &;
	log_message operator<<(std::string const& t_value) &&;

	//! \brief Insert a km::string_view in the log entry.
	//! \param t_value The value to insert.
	log_message& operator<<(string_view t_value) &;
	log_message operator<<(string_view t_value) &&;

	//! \brief Insert a km::const_string_view in the log entry.
	//! \param t_value The value to insert.
	log_message& operator<<(const_string_view t_value) &;
	log_message operator<<(const_string_view t_value) &&;

	//! \brief Insert a pointer in the log entry.
	//! \param t_value The value to insert.
	log_message& operator<<(void const* t_value) &;
	log_message operator<<(void const* t_value) &&;

	//! \brief Insert a custom object (e.g. a manipulator) in the log entry.
	//! \param t_object The custom object to insert.
	template<typename T>
	log_message& operator<<(T const& t_object) &;
	template<typename T>
	log_message operator<<(T const& t_object) &&;

private:
	void insert(char const* t_string, std::va_list t_args);
	void insert(custom_inserter t_inserter, void const* t_state);
	template<typename T>
	void insert(T const& t_value);

private:
	//! \brief pImpl state.
	state* m_state;
};

//! \brief RAII object for indenting log messages during a test.
class KM_TEST_API log_indent
{
public:
	explicit log_indent(std::size_t t_indent_value = 1);
	~log_indent();

private:
	std::size_t m_indent_level;
};

void swap(log_message& t_left, log_message& t_right) noexcept;

}

#include "log_message.inl"
