//!
//! @file   State.cc
//! @author KanjiMachine
//! @brief  Unit tests system state.
//!

#include "State.h"

#include "Module.h"
#include "Test.h"

// KM.Common
#include <KM/StringViewUtils.h>

// C++
#include <filesystem>

namespace km::test::detail_test
{
State::State() :
  m_modules{},
  m_tests{},
  m_moduleIdByPath{},
  m_testIdByName{}
{
}

State::~State()
{
	Reset();
}

std::vector<ModuleId> State::GetAllModuleIds() const
{
  std::vector<ModuleId> result;

  result.reserve(m_modules.size());
  for (auto const& [ moduleId, pModule ] : m_modules)
  {
    result.push_back(moduleId);
  }

  return result;
}

std::vector<TestId> State::GetAllTestIds() const
{
  std::vector<TestId> result;

  result.reserve(m_tests.size());
  for (auto const& [testId, pTest] : m_tests)
  {
    result.push_back(testId);
  }

  return result;
}

Module* State::GetModule(ModuleId t_id) const
{
  if (!t_id.IsValid())
  {
    return nullptr;
  }

  auto const it = m_modules.find(t_id);
  if (it == m_modules.end())
  {
    return nullptr;
  }

  return it->second.get();
}

Test* State::GetTest(TestId t_id) const
{
  if (!t_id.IsValid())
  {
    return nullptr;
  }

  auto const it = m_tests.find(t_id);
  if (it == m_tests.end())
  {
    return nullptr;
  }

  return it->second.get();
}

void State::ScanDirectory(std::filesystem::path const& t_directoryPath, IScanPolicy& t_scanPolicy)
{
  std::error_code errorCode;

  std::filesystem::directory_iterator const end;
  for (std::filesystem::directory_entry entry : std::filesystem::directory_iterator{ t_directoryPath, std::filesystem::directory_options::follow_directory_symlink, errorCode })
  {
    // @todo Maybe we can ignore some error codes.
    if (errorCode)
    {
      return;
    }

    if (entry.is_directory())
    {
      // Directory.
      std::string const directoryPath = std::filesystem::absolute(entry.path(), errorCode).generic_string();
      if (errorCode)
      {
        return;
      }

      // Check with the policy if we can visit the sub-directory.
      if (t_scanPolicy.CanVisitDirectory(toConstStringView(directoryPath)))
      {
        // Load the modules in the sub-directory.
        ScanDirectory(entry.path(), t_scanPolicy);
      }
    }
    else if (entry.is_regular_file())
    {
      // Potential module.
      std::string const absoluteModulePath = std::filesystem::absolute(entry.path(), errorCode).generic_string();
      if (errorCode)
      {
        return;
      }

      // Check with the policy if we can load this module.
      if (t_scanPolicy.CanLoadModule(toConstStringView(absoluteModulePath)))
      {
        // Attempt the scansion.
        ScanModule(entry.path());
      }
    }
    // Otherwise skip the entry.
  }
}

ModuleId State::ScanModule(std::filesystem::path const& t_modulePath)
{
  // Create a new module.
  std::error_code errorCode;
  std::string const absoluteModulePath = std::filesystem::absolute(t_modulePath, errorCode).string();
  if (errorCode)
  {
    // Invalid parameters.
    return ModuleId::Invalid();
  }

  // Check if this module has been already scanned.
  const auto it = m_moduleIdByPath.find(absoluteModulePath);
  if (it != m_moduleIdByPath.end())
  {
    // Module already scanned.
    return it->second;
  }

  auto pNewModule = std::make_unique<Module>(toConstStringView(absoluteModulePath));
  Module* const pModule = pNewModule.get();

  ModuleId const moduleId = pNewModule->GetId();
  m_moduleIdByPath.emplace(absoluteModulePath, moduleId);
  m_modules.emplace(moduleId, std::move(pNewModule));

  // Load the module to register all its tests, then unload it immediately.
  pModule->Load();
  if (!pModule->IsLoaded())
  {
    // Failed to load the module. Remove it from the list.
    m_moduleIdByPath.erase(absoluteModulePath);
    m_modules.erase(moduleId);
    return ModuleId::Invalid();
  }

  pModule->Unload();
  return moduleId;
}

TestId State::RegisterTest(ConstStringView t_testName, FnExecutor t_fnTestExecutor)
{
  if (t_testName.IsEmpty() || (t_fnTestExecutor == nullptr))
  {
    // Invalid parameters.
    return TestId::Invalid();
  }

  ModuleId const currentModuleId = Module::GetCurrentId();
  if (!currentModuleId.IsValid())
  {
    // Tests can be registered only when loading a test module.
    return TestId::Invalid();
  }

  Test* pTest = nullptr;
  std::string testName = toStdString(t_testName);
  auto const it = m_testIdByName.find(testName);
  if (it != m_testIdByName.end())
  {
    // A test with this name has been already registered.
    // Make sure it's the same test (same name and module).
    auto const testsIt = m_tests.find(it->second);
    if ((testsIt != m_tests.end()) && (testsIt->second->GetOwningModuleId() == currentModuleId))
    {
      pTest = testsIt->second.get();
    }
  }
  else
  {
    // Register a new test.
    auto pNewTest = std::make_unique<Test>(t_testName, currentModuleId);
    pTest = pNewTest.get();

    TestId const testId = pNewTest->GetId();
    m_testIdByName.emplace(std::move(testName), testId);
    m_tests.emplace(testId, std::move(pNewTest));
  }

  if ((pTest == nullptr) || !pTest->UpdateExecutor(t_fnTestExecutor))
  {
    // Couldn't register the test (conflicting with an existing test).
    return TestId::Invalid();
  }

  return pTest->GetId();
}

void State::UnregisterTest(ConstStringView t_testName)
{
  if (t_testName.IsEmpty())
  {
    // Invalid parameters.
    return;
  }

  ModuleId const currentModuleId = Module::GetCurrentId();
  if (!currentModuleId.IsValid())
  {
    // Tests can be unregistered only when unloading a test module.
    return;
  }

  std::string const testName = toStdString(t_testName);
  auto const it = m_testIdByName.find(testName);
  if (it != m_testIdByName.end())
  {
    // Found a test with this name.
    // Make sure it's the same test (same name and module).
    auto const testsIt = m_tests.find(it->second);
    if ((testsIt != m_tests.end()) && (testsIt->second->GetOwningModuleId() == currentModuleId))
    {
      // Just clear the executor, don't remove the test so that it will be remembered.
      testsIt->second->ClearExecutor();
    }
  }
}

void State::Reset()
{
  m_testIdByName.clear();
  m_moduleIdByPath.clear();
  m_tests.clear();
  m_modules.clear();
}
}
