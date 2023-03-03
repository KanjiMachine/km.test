//!
//! @file   KM/Test/System.h
//! @author KanjiMachine
//! @brief  Unit tests system and API for runners.
//!

#pragma once

#include "IScanPolicy.h"

// KM.Common
#include <KM/Id.h>
#include <KM/StringView.h>

// C++
#include <cstdint>
#include <vector>

namespace km::test
{
class KM_TEST_API System
{
public:
	System();
	~System();

private:
	void* m_pState;
};

enum class EId
{
	Module,
	Test
};

//! @brief ID type for test module objects managed by the library.
using ModuleId = Id<EId, EId::Module>;

//! @brief ID type for test objects managed by the library.
using TestId = Id<EId, EId::Test>;

//! @brief The result of a test.
struct Result
{
  //! @brief Whether the test was successful or not.
  bool isSuccessful = false;
  //! @brief In case of failure, whether the test failed with an unhandled exception or not.
  bool failedWithException = false;
  //! @brief In case of failure, it contains the name of the file where the test failed; otherwise its value is unspecified.
  ConstStringView failureFileName;
  //! @brief In case of failure, it contains the line number of the file where the test failed; otherwise its value is unspecified.
  int failureLineNumber = -1;
  //! @brief In case of failure with unhandled exception, it contains the message embedded in the exception object.
  //! The message is provided only if the exception is based on std::exception.
  ConstStringView exceptionMessage;
  //! @brief The amount of time that the test took to complete the execution, in nanoseconds.
  std::uint_least64_t durationNs = 0;

  explicit operator bool() const { return isSuccessful; }
};

//! @brief Interface for test runners.
struct IRunner
{
  virtual ~IRunner() {}

  //! @brief Callback invoked when a test logs a message.
  //! @param t_testId ID of the test.
  //! @param t_message The message to log.
  virtual void OnLog(TestId t_testId, ConstStringView t_message) = 0;

  //! @brief Callback invoked when the execution of a test starts.
  //! @param t_testId ID of the test being executed.
  virtual void OnBeginTest(TestId t_testId) = 0;

  //! @brief Callback invoked when the execution of a test has terminated.
  //! @param t_testId ID of the test that has been executed.
  //! @param t_result The result of such execution.
  virtual void OnEndTest(TestId t_testId, Result const& t_result) = 0;

  //! @brief Callback invoked when there's an attempt to execute a non-existing test.
  //! @param t_testId The invalid test ID.
  virtual void OnInvalidTestId(TestId t_testId) = 0;

  //! @brief Callback invoked before a test module is being loaded.
  //! @param t_moduleId ID of the module being loaded.
  virtual void OnBeforeModuleLoad(ModuleId t_moduleId) = 0;

  //! @brief Callback invoked after a test module has been loaded.
  //! @param t_moduleId ID of the module that has been loaded.
  virtual void OnAfterModuleLoad(ModuleId t_moduleId) = 0;

  //! @brief Callback invoked before a test module is being unloaded.
  //! @param t_moduleId ID of the module being unloaded.
  virtual void OnBeforeModuleUnload(ModuleId t_moduleId) = 0;

  //! @brief Callback invoked after a test module has been unloaded.
  //! @param t_moduleId ID of the module that has been unloaded.
  virtual void OnAfterModuleUnload(ModuleId t_moduleId) = 0;
};

//! @brief Get the list of scanned test modules.
//! @return A vector containing the IDs of the scanned modules.
KM_TEST_API std::vector<ModuleId> getModules();

//! @brief Get the list of available tests.
//! @return A vector containing the IDs of the available tests.
KM_TEST_API std::vector<TestId> getTests();

//! @brief Get the absolute path of a test module.
//! @param t_id The module ID.
//! @return The absolute path of the test module on success; an empty string otherwise.
KM_TEST_API ConstStringView getModulePath(ModuleId t_id);

//! @brief Get the name of a test.
//! @param t_id The test ID.
//! @return The name of the test on success; an empty string otherwise.
KM_TEST_API ConstStringView getTestName(TestId t_id);

//! @brief Run a selection of tests.
//! The tests are executed in the exact same order as provided.
//! @param t_tests IDs of the tests to run.
//! @param t_workingDirectory The working directory that tests can use (obtained via km::test::dir() inside a test).
//! @param t_runner The runner that will process the results of the tests.
KM_TEST_API void runTests(Span<TestId const> t_tests, ConstStringView t_workingDirectory, IRunner& t_runner);

//! @brief Scan a test module for tests.
//! @param t_modulePath Path to the test module to scan.
//! @return The ID of the scanned module on success; an invalid ID otherwise.
KM_TEST_API ModuleId scanModule(ConstStringView t_modulePath);

//! @brief Scan the given directory for test modules.
//! @param t_directoryPath Path to the directory to scan.
//! @param t_scanPolicy The scan policy to use.
KM_TEST_API void scanDirectory(ConstStringView t_directoryPath, IScanPolicy& t_scanPolicy);

//! @brief Scan the given directory for test modules.
//! This overload passes a default-constructed scan policy object to scanDirectory(ConstStringView, IScanPolicy&).
//! @tparam TScanPolicy The scan policy class to use.
//! @param t_directoryPath Path to the directory to scan.
template<typename TScanPolicy = scan_policies::LoadAll, typename = std::enable_if_t<std::is_default_constructible_v<TScanPolicy>>>
void scanDirectory(ConstStringView t_directory);

//! @brief Unload all the loaded test modules.
KM_TEST_API void reset();
}

#include "System.inl"
