//!
//! @file   System.cc
//! @author KanjiMachine
//! @brief  Unit tests system and API for runners.
//!

#include "System.h"

#include "Module.h"
#include "State.h"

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

void reset()
{
	if (detail_test::s_pState)
	{
		detail_test::s_pState->Reset();
	}
}
}
