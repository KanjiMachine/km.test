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

int scanDirectory(ConstStringView t_directory, IScanPolicy& t_scanPolicy)
{
	if (detail_test::s_pState == nullptr)
	{
		return -1;
	}

	std::filesystem::path const directory{ t_directory.GetConstBeginIterator(), t_directory.GetConstEndIterator() };
	return detail_test::s_pState->ScanDirectory(directory, t_scanPolicy);
}

std::size_t getModulesCount()
{
	if (detail_test::s_pState)
	{
		return detail_test::s_pState->GetModulesCount();
	}

	return 0;
}

ConstStringView getModulePath(std::size_t t_moduleIndex)
{
	if (detail_test::s_pState)
	{
		Module const* pModule = detail_test::s_pState->GetModule(t_moduleIndex);
		if (pModule)
		{
			std::string_view const path = pModule->GetPath();
			return { path.data(), path.length() };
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
