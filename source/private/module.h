//!
//! \file   module.h
//! \author KanjiMachine
//! \brief  Binary module containing tests definitions.
//!

#pragma once

// C++
#include <string>

// km.common
#include <km/string_view.h>

#include "system.h"

namespace km::test::detail_test
{

//! \brief Abstraction of a binary module containing tests definitions.
//! \details module IDs are tied to the object's identity, so this class is neither copyable nor movable.
class module
{
public:
	module(const_string_view t_module_path);
	module(module const&) = delete;
	module(module&&) = delete;
	~module();

	//! \brief Get the ID of the module being currently loaded/unloaded.
	//! \return The ID of the module being currently loaded/unloaded.
	static module_id get_current_id() noexcept;

	//! \brief Get the ID of this module.
	//! \return The ID of this module.
	module_id get_id() const noexcept;

	//! \return The absolute path of the loaded module; an empty string if invalid.
	const_string_view get_path() const noexcept;

	//! \return true if this represents a valid loaded module, false otherwise.
	bool is_loaded() const;

	//! \brief Load this module.
	//! \param t_pRunner The runner that is handling the tests; if provided, it will receive module load callbacks.
	void load(runner* t_pRunner = nullptr);

	//! \brief Unload this module.
	//! \param t_pRunner The runner that is handling the tests; if provided, it will receive module unload callbacks.
	void unload(runner* t_pRunner = nullptr);

	module& operator=(module const&) = delete;
	module& operator=(module&&) = delete;

private:
	//! \brief Absolute path to the module file. The format is platform-specific.
	std::string m_path;
	//! \brief Platform-specific module handle.
	void* m_handle;
};

}
