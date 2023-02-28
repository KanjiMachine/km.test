//!
//! @file   KM/Test/TestFramework.h
//! @author KanjiMachine
//! @brief  Unit tests test framework.
//!

#pragma once

#include "Logger.h"
#include "Registration.h"
#include "Test.h"

// KM.Common
#include <KM/StringView.h>

namespace km::test
{
//! @brief RAII object for indenting log messages during a test.
class KM_TEST_API LogIndent
{
public:
  explicit LogIndent(std::size_t t_indentLevel = 1);
  ~LogIndent();

private:
  std::size_t m_indentLevel;
};

//! @brief Log a message inside a test.
//! @return A log entry.
KM_TEST_API LoggerEntry log();

//! @brief Log a message inside a test.
//! @param t_szFormatMessage The message as a format string.
//! @param ... The format arguments.
KM_TEST_API void log(char const* t_szFormatMessage, ...);

//! @brief Log a message inside a test.
//! @param t_szFormatMessage The message as a format string.
//! @param t_formatArgs The format arguments.
KM_TEST_API void logv(char const* t_szFormatMessage, std::va_list t_formatArgs);

//! @return The path to the working dir that tests can use for reading and writing files.
KM_TEST_API ConstStringView dir();

//! @brief Mark the current test as failed.
//! Use KM_TEST_FAILED or KM_TEST_REQUIRED instead of calling this method directly, because those macros will supply the correct parameter values.
//! @param t_szFileName The source file name where the test failed.
//! @param t_lineNumber The source line number where the test failed.
KM_TEST_API void failure(ConstStringView t_fileName, int t_lineNumber);

//! @return true if the test has failed, false otherwise.
KM_TEST_API bool isFailed();
}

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
