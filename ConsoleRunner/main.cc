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

int main(int t_argc, char** t_pArgv)
{
  // Load all the tests available in the default sub-directory.
  int const loadedModulesCount = km::test::loadTestModules(kDefaultUnitTestsDir, km::test::module_loader_policies::LoadAll{});
  std::cout << "Loaded " << loadedModulesCount << " modules from the unit tests dir '" << std::filesystem::absolute(kDefaultUnitTestsDir) << "'.\n\n";

  // Run all the tests.
  ConsoleLogDevice logDevice;
  int testCount = 0;
  int successfulTests = 0;
  std::vector<std::tuple<std::string, char const*, int>> failedTests;
  for (km::test::Record const& test : km::test::getAllTests())
  {
    ++testCount;
    bool isSuccessful = false;
    char const* szFailureFileName = "";
    int failureLineNumber = 0;
    std::cout << "Running test '" << test.name << "'..." << std::endl;
    std::shared_ptr<km::test::Test> const pTest = test.fnFactory(&logDevice);
    if (pTest)
    {
      isSuccessful = pTest->Run("", szFailureFileName, failureLineNumber);
    }
    if (isSuccessful)
    {
      ++successfulTests;
      std::cout << "Test '" << test.name << "' SUCCEEDED.\n" << std::endl;
    }
    else
    {
      failedTests.emplace_back(test.name, szFailureFileName, failureLineNumber);
      std::cout << "Test '" << test.name << "' FAILED at file '" << szFailureFileName << "', line " << failureLineNumber << ".\n" << std::endl;
    }
  }

  // Print some stats.
  float const successRate = ((testCount > 0) ? (float(successfulTests) / float(testCount)) : 1.f) * 100.f;
  std::cout << "All tests have been run. Here are some stats:\n"
    "  Successful tests: " << successfulTests << "/" << testCount << "\n"
    "  Success rate: " << std::setprecision(2) << std::fixed << successRate << "%\n";
  if (!failedTests.empty())
  {
    std::cout << "The following tests have failed:\n";
    for (auto const& failedTest : failedTests)
    {
      std::cout << "- '" << std::get<0>(failedTest) << "'\n    File '" << std::get<1>(failedTest) << "', line " << std::get<2>(failedTest) << "\n";
    }
  }

  std::cout.flush();

  km::test::unloadAllTestModules();

  return (successfulTests < testCount) ? 1 : 0;
}
