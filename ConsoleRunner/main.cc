//!
//! @file   main.cc
//! @author KanjiMachine
//! @brief  Unit tests console runner program entry point.
//!

// KM.Test
#include <KM/Test/RunnerFramework.h>

// C++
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
  int const loadedModulesCount = km::test::loadTestModules(kDefaultUnitTestsDir, km::test::module_loader_policies::LoadAll{});
  std::cout << "Loaded " << loadedModulesCount << " modules from the unit tests dir '" << std::filesystem::absolute(kDefaultUnitTestsDir) << "'.\n\n";
  std::cout.flush();

  // Run all the tests.
  ConsoleLogDevice logDevice;
  std::vector<std::tuple<std::string_view, std::string_view, int>> failedTests;
  for (auto& [ testName, fnTestFactory ] : km::test::getAllTests())
  {
    std::shared_ptr<km::test::Test> const pTest = fnTestFactory(currentPath, &logDevice);
    if (pTest)
    {
      std::cout << "Running test '" << testName << "'..." << std::endl;
      km::test::Result const testResult = pTest->Run();
      if (testResult)
      {
        std::cout << "Test '" << testName << "' SUCCEEDED.\n";
      }
      else
      {
        failedTests.emplace_back(testName, testResult.failureFileName, testResult.failureLineNumber);
        std::cout << "Test '" << testName << "' FAILED at file '" << testResult.failureFileName << "', line " << testResult.failureLineNumber << ".\n";
      }
    }
    else
    {
      failedTests.emplace_back(testName, "<test did not start>"sv, -1);
      std::cout << "Test '" << testName << "' could not be started. Skipped.\n";
    }

    std::cout << std::endl;
  }

  // Print some stats.
  std::size_t const testCount = km::test::getAllTests().size();
  std::size_t const successfulTests = testCount - failedTests.size();
  float const successRate = ((testCount > 0) ? (float(successfulTests) / float(testCount)) : 1.f) * 100.f;
  std::cout << "All tests have been run. Here are some stats:\n"
    "  Successful tests: " << successfulTests << "/" << testCount << "\n"
    "  Success rate: " << std::setprecision(2) << std::fixed << successRate << "%\n";
  if (!failedTests.empty())
  {
    std::cout << "The following tests have failed:\n";
    for (auto& [testName, failureFileName, failureLineNumber ] : failedTests)
    {
      std::cout << "- '" << testName << "'\n    File '" << failureFileName << "', line " << failureLineNumber << "\n";
    }
  }
  std::cout.flush();

  // @todo We need an RAII system object that takes care of this automatically.
  km::test::unloadAllTestModules();

  return (successfulTests < testCount) ? 1 : 0;
}
