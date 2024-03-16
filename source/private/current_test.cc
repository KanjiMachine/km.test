//!
//! @file   current_test.cc
//! @author KanjiMachine
//! @brief  Per-thread info about the current test.
//!

#include "current_test.h"

// C++
#include <filesystem>

// km.common
#include <km/uuid.h>

namespace km::test::detail_test
{

// We're not using 'inline thread_local' due to compile issues with GCC + MinGW under Cygwin:
// > multiple definition of `TLS init function for km::test::detail_test::current_test'
// It seems to be a bug in Cygwin MinGW binutils; as a workaround, we split declaration with extern and definition.
thread_local std::optional<test_instance> current_test;

test_instance::test_instance(test_id t_id, runner& t_runner, const_string_view t_base_directory) :
	m_id{ t_id },
	m_runner{ t_runner },
	m_log_indent_level{ 0 },
	m_base_directory{ t_base_directory },
	m_directory{},
	m_result{}
{
}

test_instance::~test_instance()
{
	if (!m_directory.empty() && m_result.succeeded && m_runner.should_delete_working_directory(m_id, to_const_string_view(m_directory)))
	{
		std::error_code ec;
		std::filesystem::remove_all(m_directory, ec);
	}
}

void test_instance::ensure_working_directory()
{
	if (m_directory.empty())
	{
		std::filesystem::path const base_dir{ m_base_directory.cbegin(), m_base_directory.cend() };
		bool repeat = true;
		while (repeat)
		{
			std::filesystem::path const dir = base_dir / "km.test.workdir" / uuid::random().to_string();
			std::error_code ec;
			std::filesystem::create_directories(dir, ec);
			if (ec == std::error_code{})
			{
				m_directory = dir.string();
				m_result.working_directory = to_const_string_view(m_directory);
				repeat = false;
			}
			else if (ec != std::errc::file_exists)
			{
				repeat = false;
			}
		}
	}
}

}
