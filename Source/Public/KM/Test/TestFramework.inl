//!
//! @file   KM/Test/TestFramework.inl
//! @author KanjiMachine
//! @brief  Unit tests test framework.
//!

#pragma once

#include "TestFramework.h"

// KM.Common
#include <KM/MacroUtils.h>

#define KM_TEST_(T_TEST_NUMBER, T_TEST_NAME) \
  namespace \
  {\
  class KM_JOIN(Test_, T_TEST_NUMBER) : public ::km::test::Test \
  { \
  public: \
    using Test::Test; \
  protected: \
    virtual void Execute() override; \
  }; \
  KM_USED ::km::test::Registration KM_JOIN(s_testRegistration_, T_TEST_NUMBER) = ::km::test::Registration::Create<KM_JOIN(Test_, T_TEST_NUMBER)>(T_TEST_NAME); \
  } \
  void KM_JOIN(Test_, T_TEST_NUMBER)::Execute()

#define KM_TYPED_TEST_(T_TYPED_TEST_ID, T_TEST_NAME) \
  namespace \
  {\
  template<typename TTypeArgument> \
  class KM_JOIN(TypedTest_, T_TYPED_TEST_ID) : public ::km::test::Test \
  { \
  public: \
    using Test::Test; \
    static constexpr char s_szName[] = T_TEST_NAME; \
  protected: \
    virtual void Execute() override; \
  }; \
  } \
  template<typename TTypeArgument> \
  void KM_JOIN(TypedTest_, T_TYPED_TEST_ID)<TTypeArgument>::Execute()

#define KM_TYPED_TEST_INSTANCE_(T_TEST_NUMBER, T_TYPED_TEST_ID, T_TYPE) \
  namespace { \
  KM_USED ::km::test::Registration KM_JOIN(s_testRegistration_, T_TEST_NUMBER) = ::km::test::Registration::Create<KM_JOIN(TypedTest_, T_TYPED_TEST_ID)<T_TYPE>>(std::string(KM_JOIN(TypedTest_, T_TYPED_TEST_ID)<T_TYPE>::s_szName) + " [with type = " #T_TYPE "]"); \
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

