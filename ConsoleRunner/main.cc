//!
//! @file   main.cc
//! @author KanjiMachine
//! @brief  Unit tests console runner program entry point.
//!

// KM.Common
#include <KM/CommandLine/Option.h>
#include <KM/CommandLine/Parser.h>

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
#include <string_view>
#include <tuple>
#include <vector>

namespace
{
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
constexpr std::string_view kDefaultUnitTestsDir{ "./UnitTests" };
//! @brief Default working directory for unit tests.
constexpr std::string_view kDefaultWorkingDir{ "." };

//! @brief Parsed command line options.
struct CommandLineOptions
{
  //! @brief If true, then tests will be shuffled and executed in random order.
  bool shuffle = false;
  //! @brief Path to the directory that contains the unit test modules to load.
  std::string_view unitTestsDir = kDefaultUnitTestsDir;
  //! @brief Path to the working directory for unit tests.
  std::string_view workingDir = kDefaultWorkingDir;
};
}

int main(int t_argc, char** t_pArgv)
{
  using namespace std::string_view_literals;

  auto options = std::make_optional<CommandLineOptions>();
  if (t_argc > 0)
  {
    km::command_line::Parser<CommandLineOptions> parser(std::cerr);

    parser.AddOptionalFlag(&CommandLineOptions::shuffle)
      .WithShortOption('s')
      .WithLongOption("shuffle"sv);

    parser.AddOptionalArgument(&CommandLineOptions::unitTestsDir)
      .WithShortOption('d')
      .WithLongOption("dir"sv);

    parser.AddOptionalArgument(&CommandLineOptions::workingDir)
      .WithShortOption('w')
      .WithLongOption("working-dir"sv);

    options = parser.Parse(t_pArgv + 1);
    if (!options.has_value())
    {
      return EXIT_FAILURE;
    }
  }

  std::error_code error;

  // Determine the working directory for unit tests.
  std::string const workingDir = std::filesystem::absolute(options.value().workingDir, error).string();
  if (error)
  {
    std::cerr << "Error: Failed to determine the working directory for unit tests.";
    return EXIT_FAILURE;
  }

  // Determine the directory from which unit test modules will be loaded.
  std::string const unitTestsDir = std::filesystem::absolute(options.value().unitTestsDir, error).string();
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
  km::Span<km::test::Record const> testsSpan = km::test::getAllTests();
  if (testsSpan.empty())
  {
    std::cout << "No tests to run. Make sure the test modules have been placed in the unit tests directory, then re-run this program." << std::endl;
    return EXIT_SUCCESS;
  }

  std::vector<std::reference_wrapper<km::test::Record const>> tests(testsSpan.cbegin(), testsSpan.cend());
  if (options.value().shuffle)
  {
    // Shuffle the tests to randomize the execution order.
    std::cout << "Shuffling the tests..." << std::endl;
    std::shuffle(tests.begin(), tests.end(), std::mt19937{ std::random_device{}() });
  }

  std::cout << std::endl;

  // Run all the tests.
  std::uint_least64_t totalTestDurationNs{ 0 };
  ConsoleLogDevice logDevice;
  std::vector<std::tuple<std::string_view, std::string_view, int>> failedTests;
  for (km::test::Record const& record : tests)
  {
    std::cout << "Running test '" << record.name << "'..." << std::endl;
    km::test::Result const testResult = record.fnRun(workingDir, &logDevice);

    totalTestDurationNs += testResult.durationNs;
    auto const durationMs = std::chrono::duration_cast<std::chrono::milliseconds>(std::chrono::nanoseconds(testResult.durationNs)).count();

    if (testResult)
    {
      std::cout << "Test '" << record.name << "' SUCCEEDED after " << durationMs << "ms.\n";
    }
    else
    {
      failedTests.emplace_back(record.name, testResult.failureFileName, testResult.failureLineNumber);
      std::cout << "Test '" << record.name << "' FAILED after " << durationMs << "ms at file '" << testResult.failureFileName << "', line " << testResult.failureLineNumber << ".\n";
    }

    std::cout << std::endl;
  }

  // Print some stats.
  std::size_t const testCount = km::test::getAllTests().size();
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
    for (auto& [ testName, failureFileName, failureLineNumber ] : failedTests)
    {
      std::cout << "- '" << testName << "'\n    File '" << failureFileName << "', line " << failureLineNumber << "\n";
    }
  }
  std::cout.flush();

  // @todo We need an RAII system object that takes care of this automatically.
  km::test::unloadAllTestModules();

  return (successfulTests < testCount) ? EXIT_FAILURE : EXIT_SUCCESS;
}
