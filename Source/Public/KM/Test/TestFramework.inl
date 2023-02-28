//!
//! @file   KM/Test/TestFramework.inl
//! @author KanjiMachine
//! @brief  Unit tests test framework.
//!

#pragma once

#include "TestFramework.h"

// KM.Common
#include <KM/MacroUtils.h>
#include <KM/StringViewUtils.h>

#define KM_TEST_(T_TEST_NUMBER, T_TEST_NAME) \
  namespace km_tests \
  {\
  static void KM_JOIN(TestExecutor, T_TEST_NUMBER)(); \
  KM_USED static ::km::test::Registration KM_JOIN(s_testRegistration, T_TEST_NUMBER){ { T_TEST_NAME }, &KM_JOIN(TestExecutor, T_TEST_NUMBER) }; \
  } \
  void km_tests::KM_JOIN(TestExecutor, T_TEST_NUMBER)()

#define KM_TYPED_TEST_(T_TYPED_TEST_ID, T_TEST_NAME) \
  namespace km_tests \
  {\
  template<typename TTypeArgument> \
  static void KM_JOIN(TypedTestExecutor, T_TYPED_TEST_ID)(); \
  static constexpr char KM_JOIN(kTypedTestName, T_TYPED_TEST_ID)[] = T_TEST_NAME; \
  } \
  template<typename TTypeArgument> \
  void km_tests::KM_JOIN(TypedTestExecutor, T_TYPED_TEST_ID)()

#define KM_TYPED_TEST_INSTANCE_(T_TEST_NUMBER, T_TYPED_TEST_ID, T_TYPE) \
  namespace km_tests { \
  KM_USED static ::km::test::Registration KM_JOIN(s_typedTestRegistration, T_TEST_NUMBER){ ::km::toConstStringView(std::string(KM_JOIN(kTypedTestName, T_TYPED_TEST_ID)) +  " [with type = " #T_TYPE "]"), &KM_JOIN(TypedTestExecutor, T_TYPED_TEST_ID)<T_TYPE> }; \
  }

#define KM_TEST_TYPE_ \
  TTypeArgument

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

