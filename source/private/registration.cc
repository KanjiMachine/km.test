//!
//! \file   registration.cc
//! \author KanjiMachine
//! \brief  test registration utility.
//!

#include "registration.h"

// km.common
#include <km/string_view_utils.h>

#include "state.h"

namespace km::test
{

registration::registration(const_string_view t_test_name, executor_callback t_executor) :
	m_test_name{}
{
	if (detail_test::state && detail_test::state->register_test(t_test_name, t_executor).is_valid())
	{
		m_test_name = to_std_string(t_test_name);
	}
}

registration::~registration()
{
	// Unregister the test if it was registered before.
	if (!m_test_name.empty() && detail_test::state)
	{
		detail_test::state->unregister_test(to_const_string_view(m_test_name));
	}
}

}
