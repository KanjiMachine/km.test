//!
//! @file   System.cc
//! @author KanjiMachine
//! @brief  Unit tests system and API for runners.
//!

#include "System.h"

#include "Module.h"
#include "State.h"
#include "Test.h"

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

void runTests(Span<TestId const> t_tests, ConstStringView t_workingDirectory, IRunner& t_runner)
{
	if (detail_test::s_pState)
	{
		for (TestId testId : t_tests)
		{
			detail_test::Test* const pTest = detail_test::s_pState->GetTest(testId);
			if (pTest)
			{
				pTest->Run(t_workingDirectory, t_runner);
			}
			else
			{
				t_runner.OnInvalidTestId(testId);
			}
		}
	}
}

void scanDirectory(ConstStringView t_directory, IScanPolicy& t_scanPolicy)
{
	if (detail_test::s_pState)
	{
		std::filesystem::path const directory{ t_directory.GetConstBeginIterator(), t_directory.GetConstEndIterator() };
		detail_test::s_pState->ScanDirectory(directory, t_scanPolicy);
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
