//!
//! @file   main.cc
//! @author KanjiMachine
//! @brief  Unit tests console runner program entry point.
//!

// KM.Test
#include <KM/Test/RunnerFramework.h>

// C++
#include <chrono>
#include <filesystem>
#include <iomanip>
#include <iostream>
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
}

//! @brief Default directory where unit test modules will be searched.
constexpr std::string_view kDefaultUnitTestsDir{ "./UnitTests" };

int main(int t_argc, char** t_pArgv)
{
  using namespace std::string_view_literals;

  // Get the current working directory.
  std::error_code error;
  std::string const currentPath = std::filesystem::current_path(error).string();
  if (error)
  {
    return 0;
  }

  // Load all the tests available in the default sub-directory.
  if (km::test::loadTestModules(kDefaultUnitTestsDir, km::test::module_loader_policies::LoadAll{}) < 0)
  {
    std::cout << "Failed to load test modules from the unit tests dir '" << std::filesystem::absolute(kDefaultUnitTestsDir).string() << "'." << std::endl;
    return 0;
  }

  // Print which modules have been loaded.
  std::size_t const loadedModulesCount = km::test::getLoadedTestModulesCount();
  if (loadedModulesCount > 0)
  {
    std::cout << "Loaded " << loadedModulesCount << " module" << ((loadedModulesCount != 1) ? "s" : "") << " from the unit tests dir '" << std::filesystem::absolute(kDefaultUnitTestsDir).string() << "':\n";
    for (std::size_t i = 0; i < loadedModulesCount; ++i)
    {
      // Print the path relative from the unit tests directory.
      std::filesystem::path const modulePath = std::filesystem::relative(km::test::getLoadedTestModulePath(i), std::filesystem::absolute(kDefaultUnitTestsDir));
      std::cout << "- " << modulePath.string() << "\n";
    }
  }
  else
  {
    std::cout << "No modules loaded from the unit tests dir '" << std::filesystem::absolute(kDefaultUnitTestsDir).string() << "'.\n";
  }

  // Early out if there's no test to run.
  if (km::test::getAllTests().empty())
  {
    std::cout << "No tests to run. Make sure the test modules have been placed in the unit tests directory, then re-run this program." << std::endl;
    return 0;
  }
  std::cout << std::endl;

  // Run all the tests.
  std::uint_least64_t totalTestDurationNs{ 0 };
  ConsoleLogDevice logDevice;
  std::vector<std::tuple<std::string_view, std::string_view, int>> failedTests;
  for (auto& [ testName, fnRunTest ] : km::test::getAllTests())
  {
    std::cout << "Running test '" << testName << "'..." << std::endl;
    km::test::Result const testResult = fnRunTest(currentPath, &logDevice);

    totalTestDurationNs += testResult.durationNs;
    auto const durationMs = std::chrono::duration_cast<std::chrono::milliseconds>(std::chrono::nanoseconds(testResult.durationNs)).count();

    if (testResult)
    {
      std::cout << "Test '" << testName << "' SUCCEEDED after " << durationMs << "ms.\n";
    }
    else
    {
      failedTests.emplace_back(testName, testResult.failureFileName, testResult.failureLineNumber);
      std::cout << "Test '" << testName << "' FAILED after " << durationMs << "ms at file '" << testResult.failureFileName << "', line " << testResult.failureLineNumber << ".\n";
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

  return (successfulTests < testCount) ? 1 : 0;
}
