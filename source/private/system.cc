//!
//! @file   system.cc
//! @author KanjiMachine
//! @brief  Unit tests system and API for runners.
//!

#include "system.h"

#include "module.h"
#include "state.h"
#include "test.h"

// KM.Common
#include <KM/StringViewUtils.h>

// C++
#include <filesystem>

namespace km::test
{
System::System() :
	m_pState{}
{
	if (detail_test::s_pState == nullptr)
	{
		detail_test::s_pState = std::make_unique<detail_test::State>();
		m_pState = detail_test::s_pState.get();
	}
}

System::~System()
{
	if (detail_test::s_pState.get() == m_pState)
	{
		detail_test::s_pState.reset();
	}
}

namespace detail_test
{
//! @brief Unload a test module.
//! @param t_id The ID of the module to unload.
//! @param t_runner The runner handling the tests.
static void unloadModule(ModuleId t_id, IRunner& t_runner)
{
	detail_test::Module* const pModule = detail_test::s_pState->GetModule(t_id);
	if (pModule)
	{
		pModule->Unload(&t_runner);
	}
}
}

void runTests(Span<TestId const> t_tests, ConstStringView t_workingDirectory, IRunner& t_runner)
{
	if (detail_test::s_pState == nullptr)
	{
		return;
	}

	ModuleId previousTestModuleId;
	for (TestId testId : t_tests)
	{
		detail_test::Test* const pTest = detail_test::s_pState->GetTest(testId);
		if (pTest)
		{
			ModuleId const testModuleId = pTest->GetOwningModuleId();
			if (previousTestModuleId != testModuleId)
			{
				// The current test comes from a different module.
				// Unload the previous test's module first.
				detail_test::unloadModule(previousTestModuleId, t_runner);
				previousTestModuleId = testModuleId;
			}
			pTest->Run(t_workingDirectory, t_runner);
		}
		else
		{
			t_runner.OnInvalidTestId(testId);
		}
	}

	// Unload the module of the last executed test.
	detail_test::unloadModule(previousTestModuleId, t_runner);
}

ModuleId scanModule(ConstStringView t_modulePath)
{
	if (detail_test::s_pState)
	{
		std::filesystem::path const modulePath{ t_modulePath.GetConstBeginIterator(), t_modulePath.GetConstEndIterator() };
		return detail_test::s_pState->ScanModule(modulePath);
	}

	return ModuleId::Invalid();
}

void scanDirectory(ConstStringView t_directoryPath, IScanPolicy& t_scanPolicy)
{
	if (detail_test::s_pState)
	{
		std::filesystem::path const directoryPath{ t_directoryPath.GetConstBeginIterator(), t_directoryPath.GetConstEndIterator() };
		detail_test::s_pState->ScanDirectory(directoryPath, t_scanPolicy);
	}
}

std::vector<ModuleId> getModules()
{
	if (detail_test::s_pState)
	{
		return detail_test::s_pState->GetAllModuleIds();
	}

	return {};
}

std::vector<TestId> getTests()
{
	if (detail_test::s_pState)
	{
		return detail_test::s_pState->GetAllTestIds();
	}

	return {};
}

ConstStringView getModulePath(ModuleId t_id)
{
	if (detail_test::s_pState)
	{
		detail_test::Module const* const pModule = detail_test::s_pState->GetModule(t_id);
		if (pModule)
		{
			return pModule->GetPath();
		}
	}

	return {};
}

ConstStringView getTestName(TestId t_id)
{
	if (detail_test::s_pState)
	{
		detail_test::Test const* const pTest = detail_test::s_pState->GetTest(t_id);
		if (pTest)
		{
			return toConstStringView(pTest->GetName());
		}
	}

	return {};
}

void reset()
{
	if (detail_test::s_pState)
	{
		detail_test::s_pState->Reset();
	}
}
}
