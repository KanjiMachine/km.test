//!
//! \file   km/test/scan_policy.h
//! \author KanjiMachine
//! \brief  Unit test module scanning policy.
//!

#pragma once

// km.common
#include <km/string_view.h>

namespace km::test
{

//! \brief Interface for controlling what modules will be loaded by module scanning functions.
class scan_policy
{
public:
	virtual ~scan_policy() {}

	//! \brief Determine whether the given module should be loaded or not.
	//! \param t_module_path Absolute path to the module file to load.
	//! \return true if the module should be loaded, false otherwise.
	virtual bool can_load_module(const_string_view t_module_path) = 0;

	//! \brief Determine whether the given directory should be visited or not.
	//! \param t_directory_path Absolute path to the directory.
	//! \return true if the directory should be visited, false otherwise.
	virtual bool can_visit_directory(const_string_view t_directory_path) = 0;
};

//! \brief Namespace containing scan policies provided by the library.
namespace scan_policies
{

//! \brief Scan policy that loads all the modules in a directory, recursively.
class KM_TEST_API load_all : public scan_policy
{
public:
	// scan_policy
	virtual bool can_load_module(const_string_view /*t_module_path*/) override { return true; }
	virtual bool can_visit_directory(const_string_view /*t_directory_path*/) override { return true; }
	// ~scan_policy
};

//! \brief Scan policy that loads all the modules in a directory without recursing into sub-directories.
class KM_TEST_API load_non_recursive : public scan_policy
{
public:
	// scan_policy
	virtual bool can_load_module(const_string_view /*t_module_path*/) override { return true; }
	virtual bool can_visit_directory(const_string_view /*t_directory_path*/) override { return false; }
	// ~scan_policy
};

}

}
