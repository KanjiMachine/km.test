//!
//! \file   km/test/framework.h
//! \author KanjiMachine
//! \brief  Unit tests test framework.
//!

#pragma once

// km.common
#include <km/string_view.h>

#include "log_message.h"
#include "registration.h"

namespace km::test
{

//! \brief Log a message inside a test.
//! \return A log entry.
KM_TEST_API log_message log();

//! \brief Log a message inside a test.
//! \param t_message The message as a format string.
//! \param ... The format arguments.
KM_TEST_API void log(char const* t_message, ...);

//! \brief Log a message inside a test.
//! \param t_message The message as a format string.
//! \param t_args The format arguments.
KM_TEST_API void logv(char const* t_message, std::va_list t_args);

//! \brief Get the test's working directory path.
//! \details The working directory is different for each test and for each run (even for the same test).
//! The working directory is automatically deleted after the test ends.
//! \return The path to an existing directory that the test can use for reading and writing temporary files for the purpose of the test.
KM_TEST_API const_string_view dir();

//! \brief Mark the current test as failed.
//! \details Use KM_TEST_FAILED or KM_TEST_REQUIRED instead of calling this method directly, because those macros will supply the correct parameter values.
//! \param t_szFileName The source file name where the test failed.
//! \param t_line_number The source line number where the test failed.
KM_TEST_API void failure(const_string_view t_file_name, int t_line_number);

//! \return true if the test has failed, false otherwise.
KM_TEST_API bool is_failed() noexcept;

}

//! \brief Define a new test.
//! \param T_TEST_NAME The name of this test. It cannot be an empty string and must be unique. Tests can be organized into (nested) categories by separating them with the character '/'.
#define KM_TEST(T_TEST_NAME) \
	KM_TEST_(__COUNTER__, T_TEST_NAME)

//! \brief Define a new typed test.
//! \details Typed tests need to be "instanced" with a specific type in order to be actually executed.
//! \sa KM_TYPED_TEST_INSTANCE().
//! \param T_TYPED_TEST_ID The ID of the new typed test.
//! \param T_TEST_NAME The name of this test. It cannot be an empty string and must be unique. Tests can be organized into (nested) categories by separating them with the character '/'.
//! \param T_TYPE_PARAM_NAME The name of the type parameter that the test can use.
#define KM_TYPED_TEST(T_TYPED_TEST_ID, T_TEST_NAME, T_TYPE_PARAM_NAME) \
	KM_TYPED_TEST_(T_TYPED_TEST_ID, T_TEST_NAME, T_TYPE_PARAM_NAME)

//! \brief Define an instance of a typed test with the given type.
//! \param T_TYPED_TEST_ID The ID of the typed test to "instance".
//! \param T_TYPE The type to use for the test instance.
#define KM_TYPED_TEST_INSTANCE(T_TYPED_TEST_ID, T_TYPE) \
	KM_TYPED_TEST_INSTANCE_(__COUNTER__, T_TYPED_TEST_ID, T_TYPE)

//! \brief Macro that can be used to unconditionally mark the current test as failed.
//! \details The execution of the test is aborted.
#define KM_TEST_FAILED \
	KM_TEST_FAILED_

//! \brief Macro that can be used to evaluate a condition and mark the current test as failed if the condition evaluates to false.
//! \details In case of failure the execution of the test is aborted.
//! \param T_CHECK The condition to evaluate.
#define KM_TEST_REQUIRED(T_CHECK) \
	KM_TEST_REQUIRED_(T_CHECK)

#include "framework.inl"
