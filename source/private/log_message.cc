//!
//! @file   log_message.cc
//! @author KanjiMachine
//! @brief  Logging utilities for unit tests.
//!

#include "log_message.h"

// C++
#include <cstdio>
#include <iomanip>
#include <sstream>

// km.common
#include <km/string_view_utils.h>

#include "current_test.h"
#include "system.h"

namespace km::test
{

struct log_message::state
{
	std::stringstream buffer;
};

log_message::log_message() :
	m_state(new state{})
{
	detail_test::_current_test const* const info = detail_test::current_test.get();
	if (info)
	{
		// Apply the current indentation settings.
		m_state->buffer << std::setw(info->log_indent_level * 2) << std::setfill(' ') << "";
	}
}

log_message::log_message(log_message&& t_other) noexcept :
	m_state(std::exchange(t_other.m_state, nullptr))
{
}

log_message::~log_message()
{
	if (m_state)
	{
		detail_test::_current_test const* const info = detail_test::current_test.get();
		if (info)
		{
			info->current_runner.on_log(info->current_test_id, to_const_string_view(m_state->buffer.str()));
		}
		delete m_state;
	}
}

log_message& log_message::operator=(log_message t_other) noexcept
{
	swap(t_other);
	return *this;
}

void log_message::swap(log_message& t_other) noexcept
{
	using std::swap;
	swap(m_state, t_other.m_state);
}

log_message& log_message::operator()(char const* t_string, ...) &
{
	std::va_list args;
	va_start(args, t_string);
	insert(t_string, args);
	va_end(args);
	return *this;
}

log_message log_message::operator()(char const* t_string, ...) &&
{
	std::va_list args;
	va_start(args, t_string);
	insert(t_string, args);
	va_end(args);
	return std::move(*this);
}

log_message& log_message::operator()(char const* t_string, std::va_list t_args) &
{
	insert(t_string, t_args);
	return *this;
}

log_message log_message::operator()(char const* t_string, std::va_list t_args) &&
{
	return std::move(operator()(t_string, t_args));
}

log_message& log_message::operator<<(unsigned int t_value) &
{
	insert(t_value);
	return *this;
}

log_message log_message::operator<<(unsigned int t_value) &&
{
	return std::move(operator<<(t_value));
}

log_message& log_message::operator<<(unsigned char t_value) &
{
	insert(t_value);
	return *this;
}

log_message log_message::operator<<(unsigned char t_value) &&
{
	return std::move(operator<<(t_value));
}

log_message& log_message::operator<<(unsigned short t_value) &
{
	insert(t_value);
	return *this;
}

log_message log_message::operator<<(unsigned short t_value) &&
{
	return std::move(operator<<(t_value));
}

log_message& log_message::operator<<(unsigned long t_value) &
{
	insert(t_value);
	return *this;
}

log_message log_message::operator<<(unsigned long t_value) &&
{
	return std::move(operator<<(t_value));
}

log_message& log_message::operator<<(unsigned long long t_value) &
{
	insert(t_value);
	return *this;
}

log_message log_message::operator<<(unsigned long long t_value) &&
{
	return std::move(operator<<(t_value));
}

log_message& log_message::operator<<(signed int t_value) &
{
	insert(t_value);
	return *this;
}

log_message log_message::operator<<(signed int t_value) &&
{
	return std::move(operator<<(t_value));
}

log_message& log_message::operator<<(signed char t_value) &
{
	insert(t_value);
	return *this;
}

log_message log_message::operator<<(signed char t_value) &&
{
	return std::move(operator<<(t_value));
}

log_message& log_message::operator<<(signed short t_value) &
{
	insert(t_value);
	return *this;
}

log_message log_message::operator<<(signed short t_value) &&
{
	return std::move(operator<<(t_value));
}

log_message& log_message::operator<<(signed long t_value) &
{
	insert(t_value);
	return *this;
}

log_message log_message::operator<<(signed long t_value) &&
{
	return std::move(operator<<(t_value));
}

log_message& log_message::operator<<(signed long long t_value) &
{
	insert(t_value);
	return *this;
}

log_message log_message::operator<<(signed long long t_value) &&
{
	return std::move(operator<<(t_value));
}

log_message& log_message::operator<<(char t_value) &
{
	insert(t_value);
	return *this;
}

log_message log_message::operator<<(char t_value) &&
{
	return std::move(operator<<(t_value));
}

log_message& log_message::operator<<(bool t_value) &
{
	insert(t_value);
	return *this;
}

log_message log_message::operator<<(bool t_value) &&
{
	return std::move(operator<<(t_value));
}

log_message& log_message::operator<<(float t_value) &
{
	insert(t_value);
	return *this;
}

log_message log_message::operator<<(float t_value) &&
{
	return std::move(operator<<(t_value));
}

log_message& log_message::operator<<(double t_value) &
{
	insert(t_value);
	return *this;
}

log_message log_message::operator<<(double t_value) &&
{
	return std::move(operator<<(t_value));
}

log_message& log_message::operator<<(long double t_value) &
{
	insert(t_value);
	return *this;
}

log_message log_message::operator<<(long double t_value) &&
{
	return std::move(operator<<(t_value));
}

log_message& log_message::operator<<(char const* t_value) &
{
	insert(to_string_view(t_value));
	return *this;
}

log_message log_message::operator<<(char const* t_value) &&
{
	return std::move(operator<<(t_value));
}

log_message& log_message::operator<<(std::string const& t_value) &
{
	insert(t_value);
	return *this;
}

log_message log_message::operator<<(std::string const& t_value) &&
{
	return std::move(operator<<(t_value));
}

log_message& log_message::operator<<(string_view t_value) &
{
	insert(t_value);
	return *this;
}

log_message log_message::operator<<(string_view t_value) &&
{
	return std::move(operator<<(t_value));
}

log_message& log_message::operator<<(const_string_view t_value) &
{
	insert(t_value);
	return *this;
}

log_message log_message::operator<<(const_string_view t_value) &&
{
	return std::move(operator<<(t_value));
}

log_message& log_message::operator<<(void const* t_value) &
{
	insert(t_value);
	return *this;
}

log_message log_message::operator<<(void const* t_value) &&
{
	return std::move(operator<<(t_value));
}

void log_message::insert(char const* t_string, std::va_list t_args)
{
	if (m_state)
	{
		std::va_list args;

		va_copy(args, t_args);
		int const count = std::vsnprintf(nullptr, 0, t_string, args);
		va_end(args);

		if (count > 0)
		{
			std::size_t const buffer_size = std::size_t(count) + 1;
			std::unique_ptr<char[]> buffer = std::make_unique<char[]>(buffer_size);

			va_copy(args, t_args);
			std::vsnprintf(buffer.get(), buffer_size, t_string, args);
			va_end(args);

			m_state->buffer.write(buffer.get(), count);
		}
	}
}

void log_message::insert(custom_inserter t_inserter, void const* t_state)
{
	if (m_state)
	{
		t_inserter(m_state->buffer, t_state);
	}
}

template<typename T>
void log_message::insert(T const& t_value)
{
	if (m_state)
	{
		m_state->buffer << t_value;
	}
}

log_indent::log_indent(std::size_t t_indent_level) :
	m_indent_level{ 0 }
{
	if (t_indent_level > 0)
	{
		detail_test::_current_test* const info = detail_test::current_test.get();
		if (info)
		{
			m_indent_level = t_indent_level;
			info->log_indent_level += t_indent_level;
		}
	}
}

log_indent::~log_indent()
{
	if (m_indent_level > 0)
	{
		detail_test::_current_test* const info = detail_test::current_test.get();
		if (info)
		{
			info->log_indent_level -= m_indent_level;
		}
	}
}

}
