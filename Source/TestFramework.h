//!
//! @file   TestFramework.h
//! @author KanjiMachine
//! @brief  Unit tests test framework.
//!

#pragma once

#include "LogDevice.h"
#include "Test.h"

//! @brief Define a new test.
//! @param T_TEST_NAME The name of this test. It cannot be an empty string and must be unique. Tests can be organized into (nested) categories by separating them with the character '/'.
#define KM_TEST(T_TEST_NAME) \
  KM_TEST_(__COUNTER__, T_TEST_NAME)

//! @brief Define a new typed test.
//! Typed tests need to be "instanced" with a specific type in order to be actually executed.
//! @see KM_TYPED_TEST_INSTANCE().
//! @param T_TYPED_TEST_ID The ID of the new typed test.
//! @param T_TEST_NAME The name of this test. It cannot be an empty string and must be unique. Tests can be organized into (nested) categories by separating them with the character '/'.
#define KM_TYPED_TEST(T_TYPED_TEST_ID, T_TEST_NAME) \
  KM_TYPED_TEST_(T_TYPED_TEST_ID, T_TEST_NAME)

//! @brief Define an instance of a typed test with the given type.
//! @param T_TYPED_TEST_ID The ID of the typed test to "instance".
//! @param T_TYPE The type to use for the test instance.
#define KM_TYPED_TEST_INSTANCE(T_TYPED_TEST_ID, T_TYPE) \
  KM_TYPED_TEST_INSTANCE_(__COUNTER__, T_TYPED_TEST_ID, T_TYPE)

//! @brief Macro that can be used inside a typed test to refer to the typed test's type parameter.
//! The result of this macro is a type.
#define KM_TEST_TYPE \
  KM_TEST_TYPE_

//! @brief Macro that can be used to unconditionally mark the current test as failed.
//! The execution of the test is aborted.
#define KM_TEST_FAILED \
  KM_TEST_FAILED_

//! @brief Macro that can be used to evaluate a condition and mark the current test as failed if the condition evaluates to false.
//! In case of failure the execution of the test is aborted.
//! @param T_CHECK The condition to evaluate.
#define KM_TEST_REQUIRED(T_CHECK) \
  KM_TEST_REQUIRED_(T_CHECK)

#include "TestFramework.inl"
