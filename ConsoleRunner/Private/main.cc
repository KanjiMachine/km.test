//!
//! @file   main.cc
//! @author KanjiMachine
//! @brief  Unit tests console runner program entry point.
//!

// KM.Common
#include <KM/CommandLine/Parser.h>
#include <KM/StringViewUtils.h>

// KM.Test
#include <KM/Test/System.h>

// C++
#include <algorithm>
#include <chrono>
#include <filesystem>
#include <functional>
#include <iomanip>
#include <iostream>
#include <random>
#include <string>
#include <vector>

namespace
{
using namespace km::literals;

//! @brief Info about failed tests.
struct FailedTestInfo
{
  //! @brief Id of the failed test.
  km::test::TestId id;
  //! @brief If true, then the test failed with an exception.
  bool failedWithException;
  //! @brief Name of the file where the failure was triggered.
  std::string failureFileName;
  //! @brief Line number where the failure was triggered.
  int failureLineNumber;
  //! @brief The exception's message (if the test failed with an exception).
  std::string exceptionMessage;

  FailedTestInfo(km::test::TestId t_testId, km::test::Result const& t_result) :
    id{ t_testId },
    failedWithException{ t_result.failedWithException },
    failureFileName{ km::toStdString(t_result.failureFileName) },
    failureLineNumber{ t_result.failureLineNumber },
    exceptionMessage{ km::toStdString(t_result.exceptionMessage) }
  {
  }
};

//! @brief Test runner implementation.
class ConsoleRunner : public km::test::IRunner
{
public:
  ConsoleRunner() :
    m_failedTests{},
    m_totalDurationNs{ 0 }
  {
  }

  //! @brief Get info about the failed tests.
  //! @return A vector containing info about the failed tests.
  std::vector<FailedTestInfo> const& GetFailedTests() const { return m_failedTests; }

  //! @brief Get the total duration of the tests.
  //! @return The total duration of the tests in nanoseconds.
  std::chrono::nanoseconds GetTotalDuration() const
  {
    return std::chrono::nanoseconds{ m_totalDurationNs };
  }

  // IRunner
  virtual void OnLog(km::test::TestId /*t_testId*/, km::ConstStringView t_message) override
  {
    std::cout << "- " << t_message << std::endl;
  }

  virtual void OnBeginTest(km::test::TestId t_testId) override
  {
    std::cout << "Running test '" << km::test::getTestName(t_testId) << "'..." << std::endl;
  }

  virtual void OnEndTest(km::test::TestId t_testId, km::test::Result const& t_result) override
  {
    km::ConstStringView const testName = km::test::getTestName(t_testId);
    m_totalDurationNs += t_result.durationNs;
    auto const durationMs = std::chrono::duration_cast<std::chrono::milliseconds>(std::chrono::nanoseconds(t_result.durationNs)).count();
    if (t_result)
    {
      std::cout << "Test '" << testName << "' SUCCEEDED after " << durationMs << "ms.\n";
    }
    else
    {
      FailedTestInfo const& lastFailure = m_failedTests.emplace_back(t_testId, t_result);

      std::cout << "Test '" << testName << "' FAILED after " << durationMs << "ms at file ";
      if (lastFailure.failureFileName.empty())
      {
        std::cout << "<unknown>";
      }
      else
      {
        std::cout << "'" << lastFailure.failureFileName << "'";
      }
      std::cout << ", line ";
      if (lastFailure.failureLineNumber < 0)
      {
        std::cout << "<unknown>";
      }
      else
      {
        std::cout << lastFailure.failureLineNumber;
      }
      if (lastFailure.failedWithException)
      {
        if (lastFailure.exceptionMessage.empty())
        {
          std::cout << ", with an unknown exception";
        }
        else
        {
          std::cout << ", with exception: '" << lastFailure.exceptionMessage << "'";
        }
      }
      std::cout << ".\n";
    }

    std::cout << std::endl;
  }

  virtual void OnInvalidTestId(km::test::TestId /*t_testId*/) override
  {
    // Unhandled.
  }

  virtual void OnBeforeModuleLoad(km::test::ModuleId /*t_moduleId*/) override
  {
    // Unhandled.
  }

  virtual void OnAfterModuleLoad(km::test::ModuleId t_moduleId) override
  {
    std::cout << "Loaded test module '" << km::test::getModulePath(t_moduleId) << "'.\n" << std::endl;
  }

  virtual void OnBeforeModuleUnload(km::test::ModuleId /*t_moduleId*/) override
  {
    // Unhandled.
  }

  virtual void OnAfterModuleUnload(km::test::ModuleId t_moduleId) override
  {
    std::cout << "Unloaded test module '" << km::test::getModulePath(t_moduleId) << "'.\n" << std::endl;
  }
  // ~IRunner

private:
  std::vector<FailedTestInfo> m_failedTests;
  std::uint_least64_t m_totalDurationNs;
};

//! @brief Default directory where unit test modules will be searched.
constexpr km::ConstStringView kDefaultUnitTestsDir = "UnitTests"_sv;
//! @brief Default working directory for unit tests.
constexpr km::ConstStringView kDefaultWorkingDir = "."_sv;

//! @brief Parsed command line options.
struct CommandLineOptions
{
  //! @brief If true, then tests will be shuffled and executed in random order.
  bool shuffle = false;
  //! @brief List of test modules to scan.
  std::vector<km::ConstStringView> modulesToScan;
  //! @brief List of directories to scan for test modules.
  std::vector<km::ConstStringView> directoriesToScan;
  //! @brief Path to the working directory for unit tests.
  km::ConstStringView workingDir = kDefaultWorkingDir;
};

//! @brief Convert a string view to std::filesystem::path.
//! @param t_string The string view to convert.
//! @return The string view as std::filesystem::path.
std::filesystem::path toPath(km::ConstStringView t_string)
{
  return { t_string.GetConstBeginIterator(), t_string.GetConstEndIterator() };
}
}

int main(int t_argc, char** t_argv)
{
  using namespace km::literals;

  CommandLineOptions options{};
  if (t_argc > 0)
  {
    km::command_line::Parser<CommandLineOptions> parser(km::toStringView(t_argv[0]), std::cerr);

    parser.SetProgramTitle("KM.Test Console Runner"_sv);
    parser.SetProgramDescription(
      "Utility program that loads unit tests from test modules and executes them.\n"
      "The execution can be customized through options."_sv);

    parser.AddHelpOption();
    parser.SetHelpOutputStream(std::cout);

    parser.AddOptionalFlag(&CommandLineOptions::shuffle)
      .WithDescription("Execute the unit tests in a random order."_sv)
      .WithShortOption('s')
      .WithLongOption("shuffle"_sv);

    parser.AddOptionalArgument(&CommandLineOptions::modulesToScan, "module-path"_sv)
      .WithDescription("Add <module-path> to the list of unit test modules to load."_sv)
      .WithShortOption('m')
      .WithLongOption("module"_sv);

    parser.AddOptionalArgument(&CommandLineOptions::directoriesToScan, "directory-path"_sv)
      .WithDescription("Add <directory-path> to the list of directories to scan for unit test modules."_sv)
      .WithShortOption('d')
      .WithLongOption("directory"_sv);

    parser.AddOptionalArgument(&CommandLineOptions::workingDir, "directory"_sv)
      .WithDescription("Override the working directory for unit tests."_sv)
      .WithShortOption('w')
      .WithLongOption("working-directory"_sv);

    parser.SetProgramFootNotes("If no module or directory is specified with -m or -d, then the program will behave as if the single optional argument \"-d 'UnitTests'\" was specified."_sv);

    switch (parser.Parse(options, t_argv + 1))
    {
    case km::command_line::EParseResult::Success:
      break;

    case km::command_line::EParseResult::Help:
      // Stop here.
      return EXIT_SUCCESS;

    default:
      return EXIT_FAILURE;
    }
  }

  std::error_code error;

  // Determine the working directory for unit tests.
  std::string const workingDir = std::filesystem::absolute(toPath(options.workingDir), error).string();
  if (error)
  {
    std::cerr << "Error: Failed to determine the working directory for unit tests.";
    return EXIT_FAILURE;
  }

  if (options.modulesToScan.empty() && options.directoriesToScan.empty())
  {
    // Scan the default directory.
    options.directoriesToScan.emplace_back(kDefaultUnitTestsDir);
  }

  // Init the test system.
  km::test::System const testSystem;

  // Scan the modules in the module list first.
  for (km::ConstStringView modulePath : options.modulesToScan)
  {
    std::filesystem::path const moduleAbsolutePath = std::filesystem::absolute(toPath(modulePath));
    std::cout << "Scanning unit test module '" << moduleAbsolutePath.string() << "'...\n";
    km::test::scanModule(modulePath);
  }

  // Then, scan the directories in the directory list.
  for (km::ConstStringView directoryPath : options.directoriesToScan)
  {
    std::filesystem::path const directoryAbsolutePath = std::filesystem::absolute(toPath(directoryPath));
    std::cout << "Scanning directory '" << directoryAbsolutePath.string() << "'...\n";
    km::test::scanDirectory(directoryPath);
  }

  // Print which modules have been loaded.
  std::vector<km::test::ModuleId> const modules = km::test::getModules();
  if (modules.size() > 0)
  {
    std::cout << "Found " << modules.size() << " unit test module" << ((modules.size() != 1) ? "s" : "") << ":\n";
    for (km::test::ModuleId moduleId : modules)
    {
      // Print the path relative from the unit tests directory.
      std::filesystem::path const moduleAbsolutePath = std::filesystem::absolute(toPath(km::test::getModulePath(moduleId)));
      std::cout << "- " << moduleAbsolutePath.string() << "\n";
    }
  }
  else
  {
    std::cout << "No unit test modules loaded.\n";
  }

  // Early out if there's no test to run.
  std::vector<km::test::TestId> tests = km::test::getTests();
  if (tests.empty())
  {
    std::cout << "No tests to run. Make sure the test modules have been placed in the unit tests directory, then re-run this program." << std::endl;
    return EXIT_SUCCESS;
  }

  if (options.shuffle)
  {
    // Shuffle the tests to randomize the execution order.
    std::cout << "Shuffling the tests..." << std::endl;
    std::shuffle(tests.begin(), tests.end(), std::mt19937{ std::random_device{}() });
  }

  std::cout << std::endl;

  // Run the tests.
  ConsoleRunner runner;
  km::test::runTests(km::toSpan(tests), km::toConstStringView(workingDir), runner);

  // Print some stats.
  std::vector<FailedTestInfo> const& failedTests = runner.GetFailedTests();
  std::size_t const testCount = tests.size();
  std::size_t const successfulTests = testCount - failedTests.size();
  auto const totalTestDurationMs = std::chrono::duration_cast<std::chrono::milliseconds>(runner.GetTotalDuration()).count();
  float const successRate = ((testCount > 0) ? (float(successfulTests) / float(testCount)) : 1.f) * 100.f;
  std::cout << "All tests have been run. Here are some stats:\n"
    "  Successful tests: " << successfulTests << "/" << testCount << "\n"
    "  Success rate: " << std::setprecision(2) << std::fixed << successRate << "%\n"
    "  Total time: " << totalTestDurationMs << "ms\n";
  if (!failedTests.empty())
  {
    std::cout << "The following tests have failed:\n";
    for (FailedTestInfo const& info : failedTests)
    {
      std::cout << "- '" << km::test::getTestName(info.id) << "'\n    File ";
      if (info.failureFileName.empty())
      {
        std::cout << "<unknown>";
      }
      else
      {
        std::cout << "'" << info.failureFileName << "'";
      }
      std::cout << ", line ";
      if (info.failureLineNumber < 0)
      {
        std::cout << "<unknown>";
      }
      else
      {
        std::cout << info.failureLineNumber;
      }
      std::cout << "\n";
      if (info.failedWithException)
      {
        if (info.exceptionMessage.empty())
        {
          std::cout << "      with an unknown exception\n";
        }
        else
        {
          std::cout << "      with exception '" << info.exceptionMessage << "'\n";
        }
      }
    }
  }
  std::cout.flush();

  return (successfulTests < testCount) ? EXIT_FAILURE : EXIT_SUCCESS;
}
