//!
//! @file   main.cc
//! @author KanjiMachine
//! @brief  Unit tests console runner program entry point.
//!

// KM.Common
#include <KM/CommandLine/Parser.h>
#include <KM/StringViewUtils.h>

// KM.Test
#include <KM/Test/RunnerFramework.h>

// C++
#include <algorithm>
#include <chrono>
#include <filesystem>
#include <functional>
#include <iomanip>
#include <iostream>
#include <random>
#include <string>
#include <tuple>
#include <vector>

namespace
{
using namespace km::literals;

//! @brief Simple log device that outputs the log messages into the console.
class ConsoleLogDevice : public km::test::ILogDevice
{
  // ILogDevice
  virtual void Log(std::string_view t_message) override
  {
    std::cout << "- " << t_message << std::endl;
  }
  // ~ILogDevice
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
  //! @brief Path to the directory that contains the unit test modules to load.
  km::ConstStringView unitTestsDir = kDefaultUnitTestsDir;
  //! @brief Path to the working directory for unit tests.
  km::ConstStringView workingDir = kDefaultWorkingDir;
};
}

std::filesystem::path toPath(km::ConstStringView t_string)
{
  return std::string{ t_string.GetBeginIterator(), t_string.GetEndIterator() };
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

    parser.AddOptionalArgument(&CommandLineOptions::unitTestsDir, "directory"_sv)
      .WithDescription("Override the directory where unit test modules will be loaded from."_sv)
      .WithShortOption('d')
      .WithLongOption("dir"_sv);

    parser.AddOptionalArgument(&CommandLineOptions::workingDir, "directory"_sv)
      .WithDescription("Override the working directory for unit tests."_sv)
      .WithShortOption('w')
      .WithLongOption("working-dir"_sv);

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

  // Determine the directory from which unit test modules will be loaded.
  std::string const unitTestsDir = std::filesystem::absolute(toPath(options.unitTestsDir), error).string();
  if (error)
  {
    std::cerr << "Error: Failed to determine the unit test modules directory.";
    return EXIT_FAILURE;
  }

  // Load all the tests available in the unit tests directory.
  if (km::test::loadTestModules(unitTestsDir, km::test::module_loader_policies::LoadAll{}) < 0)
  {
    std::cerr << "Error: Failed to load test modules from the unit tests dir '" << unitTestsDir << "'." << std::endl;
    return EXIT_FAILURE;
  }

  // Print which modules have been loaded.
  std::size_t const loadedModulesCount = km::test::getLoadedTestModulesCount();
  if (loadedModulesCount > 0)
  {
    std::cout << "Loaded " << loadedModulesCount << " module" << ((loadedModulesCount != 1) ? "s" : "") << " from the unit tests dir '" << unitTestsDir << "':\n";
    for (std::size_t i = 0; i < loadedModulesCount; ++i)
    {
      // Print the path relative from the unit tests directory.
      std::filesystem::path const modulePath = std::filesystem::relative(km::test::getLoadedTestModulePath(i), unitTestsDir);
      std::cout << "- " << modulePath.string() << "\n";
    }
  }
  else
  {
    std::cout << "No modules loaded from the unit tests dir '" << unitTestsDir << "'.\n";
  }

  // Early out if there's no test to run.
  km::Span<km::test::Test const> testsSpan = km::test::getAllTests();
  if (testsSpan.IsEmpty())
  {
    std::cout << "No tests to run. Make sure the test modules have been placed in the unit tests directory, then re-run this program." << std::endl;
    return EXIT_SUCCESS;
  }

  std::vector<std::reference_wrapper<km::test::Test const>> tests(testsSpan.GetConstBeginIterator(), testsSpan.GetConstEndIterator());
  if (options.shuffle)
  {
    // Shuffle the tests to randomize the execution order.
    std::cout << "Shuffling the tests..." << std::endl;
    std::shuffle(tests.begin(), tests.end(), std::mt19937{ std::random_device{}() });
  }

  std::cout << std::endl;

  // Run all the tests.
  std::uint_least64_t totalTestDurationNs{ 0 };
  ConsoleLogDevice logDevice;
  std::vector<std::pair<km::ConstStringView, km::test::Result>> failedTests;
  for (km::test::Test const& record : tests)
  {
    std::cout << "Running test '" << record.GetName() << "'..." << std::endl;
    km::test::Result const testResult = record.Run(km::toConstStringView(workingDir), logDevice);

    totalTestDurationNs += testResult.durationNs;
    auto const durationMs = std::chrono::duration_cast<std::chrono::milliseconds>(std::chrono::nanoseconds(testResult.durationNs)).count();

    if (testResult)
    {
      std::cout << "Test '" << record.GetName() << "' SUCCEEDED after " << durationMs << "ms.\n";
    }
    else
    {
      failedTests.emplace_back(km::toConstStringView(record.GetName()), testResult);
      std::cout << "Test '" << record.GetName() << "' FAILED after " << durationMs << "ms at file ";
      if (testResult.failureFileName.IsEmpty())
      {
        std::cout << "<unknown>";
      }
      else
      {
        std::cout << "'" << testResult.failureFileName << "'";
      }
      std::cout << ", line ";
      if (testResult.failureLineNumber < 0)
      {
        std::cout << "<unknown>";
      }
      else
      {
        std::cout << testResult.failureLineNumber;
      }
      if (testResult.failedWithException)
      {
        if (testResult.exceptionMessage.empty())
        {
          std::cout << ", with an unknown exception";
        }
        else
        {
          std::cout << ", with exception: '" << testResult.exceptionMessage << "'";
        }
      }
      std::cout << ".\n";
    }

    std::cout << std::endl;
  }

  // Print some stats.
  std::size_t const testCount = km::test::getAllTests().GetSize();
  std::size_t const successfulTests = testCount - failedTests.size();
  auto const totalTestDurationMs = std::chrono::duration_cast<std::chrono::milliseconds>(std::chrono::nanoseconds(totalTestDurationNs)).count();
  float const successRate = ((testCount > 0) ? (float(successfulTests) / float(testCount)) : 1.f) * 100.f;
  std::cout << "All tests have been run. Here are some stats:\n"
    "  Successful tests: " << successfulTests << "/" << testCount << "\n"
    "  Success rate: " << std::setprecision(2) << std::fixed << successRate << "%\n"
    "  Total time: " << totalTestDurationMs << "ms\n";
  if (!failedTests.empty())
  {
    std::cout << "The following tests have failed:\n";
    for (auto& [ testName, testResult ] : failedTests)
    {
      std::cout << "- '" << testName << "'\n    File ";
      if (testResult.failureFileName.IsEmpty())
      {
        std::cout << "<unknown>";
      }
      else
      {
        std::cout << "'" << testResult.failureFileName << "'";
      }
      std::cout << ", line ";
      if (testResult.failureLineNumber < 0)
      {
        std::cout << "<unknown>";
      }
      else
      {
        std::cout << testResult.failureLineNumber;
      }
      std::cout << "\n";
      if (testResult.failedWithException)
      {
        if (testResult.exceptionMessage.empty())
        {
          std::cout << "      with an unknown exception\n";
        }
        else
        {
          std::cout << "      with exception '" << testResult.exceptionMessage << "'\n";
        }
      }
    }
  }
  std::cout.flush();

  // @todo We need an RAII system object that takes care of this automatically.
  km::test::unloadAllTestModules();

  return (successfulTests < testCount) ? EXIT_FAILURE : EXIT_SUCCESS;
}
