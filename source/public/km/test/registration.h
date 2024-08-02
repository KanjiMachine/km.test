//!
//! \file   km/test/registration.h
//! \author KanjiMachine
//! \brief  test registration utility.
//!

#pragma once

// C++
#include <string>

// km.common
#include <km/string_view.h>

namespace km::test
{

//! \brief Signature of test executor functions.
using executor_callback = void(*)();

//! \brief Test registration class.
//! \details KM_TEST() uses this class to perform test registration during static initialization.
class KM_TEST_API registration
{
public:
	registration(const_string_view t_test_name, executor_callback t_executor);
	~registration();

private:
	//! \brief The registered test's name. If it's empty, then the test registration has failed.
	std::string m_test_name;
};

}
