//!
//! @file   km/test/framework.inl
//! @author KanjiMachine
//! @brief  Unit tests test framework.
//!

#pragma once

#include "framework.h"

// km.common
#include <km/macro_utils.h>
#include <km/string_view_utils.h>

#define KM_TEST_(T_TEST_NUMBER, T_TEST_NAME) \
	namespace km_tests \
	{\
	static void KM_JOIN(_test_executor_, T_TEST_NUMBER)(); \
	KM_USED static ::km::test::registration KM_JOIN(_test_registration_, T_TEST_NUMBER){ { T_TEST_NAME }, &KM_JOIN(_test_executor_, T_TEST_NUMBER) }; \
	} \
	void km_tests::KM_JOIN(_test_executor_, T_TEST_NUMBER)()

#define KM_TYPED_TEST_(T_TYPED_TEST_ID, T_TEST_NAME) \
	namespace km_tests \
	{\
	template<typename TypeArgument> \
	static void KM_JOIN(_typed_test_executor_, T_TYPED_TEST_ID)(); \
	static constexpr char KM_JOIN(_typed_test_name_, T_TYPED_TEST_ID)[] = T_TEST_NAME; \
	} \
	template<typename TypeArgument> \
	void km_tests::KM_JOIN(_typed_test_executor_, T_TYPED_TEST_ID)()

#define KM_TYPED_TEST_INSTANCE_(T_TEST_NUMBER, T_TYPED_TEST_ID, T_TYPE) \
	namespace km_tests { \
	KM_USED static ::km::test::registration KM_JOIN(_typed_test_registration_, T_TEST_NUMBER){ ::km::to_const_string_view(std::string(KM_JOIN(_typed_test_name_, T_TYPED_TEST_ID)) +  " [with type = " #T_TYPE "]"), &KM_JOIN(_typed_test_executor_, T_TYPED_TEST_ID)<T_TYPE> }; \
	}

#define KM_TEST_TYPE_ \
	TypeArgument

#define KM_TEST_FAILED_ \
	do \
	{ \
		::km::test::failure({ __FILE__ }, __LINE__); \
		return; \
	} \
	while (false)

#define KM_TEST_REQUIRED_(T_CHECK) \
	do \
	{ \
		if (!(T_CHECK)) \
		{ \
			::km::test::failure({ __FILE__ }, __LINE__); \
			return; \
		} \
	} \
	while (false)

