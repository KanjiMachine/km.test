//!
//! \file   test.h
//! \author KanjiMachine
//! \brief  Unit test object.
//!

#pragma once

// C++
#include <cstdint>
#include <memory>
#include <string>

// km.common
#include <km/string_view.h>

#include "registration.h"
#include "system.h"

namespace km::test::detail_test
{

//! \brief Class that describes and executes a test.
//! \details test IDs are tied to the object's identity, so this class is neither copyable nor movable.
class test
{
public:
	test(const_string_view t_test_name, module_id t_owning_module_id);
	test(test const&) = delete;
	test(test&&) = delete;

	//! \brief Get the ID of this test.
	//! \return The ID of this test.
	test_id get_id() const noexcept;

	//! \brief Get the name of this test.
	//! \return The name of this test.
	const std::string& get_name() const noexcept { return m_name; }

	//! \brief Get the ID of the module that owns this test.
	//! \return The ID of the module that owns this test.
	module_id get_owning_module_id() const noexcept { return m_owning_module_id; }

	//! \brief Update the executor function for this test.
	//! \details Once set, an executor function cannot be changed until clear_executor() is called.
	//! \param t_executor The new executor function.
	//! \return true if the executor function was updated successfully; false otherwise.
	bool update_executor(executor_callback t_executor) noexcept;

	//! \brief Clear the executor function set on this test.
	//! \details This function is called when the module that owns the test is unloaded, causing the executor function to not be available anymore.
	void clear_executor() noexcept;

	//! \brief Run this test.
	//! \details The module that owns this test will be loaded automatically if necessary.
	//! \param t_work_dir The working directory for the test.
	//! \param t_runner The runner that handles the test.
	void run(const_string_view t_work_dir, runner& t_runner);

	test& operator=(test const&) = delete;
	test& operator=(test&&) = delete;

private:
	//! \brief Load the module that owns this test, if not already loaded.
	//! \details Loading the module ensures that the executor function is properly set.
	//! \param t_runner The runner that handles the test.
	void load_owning_module(runner& t_runner);

private:
	//! \brief The name of the test.
	//! \details Tests must have an unique name.
	//! Empty names are not allowed.
	//! The character '/' allows to organize tests into categories and reduce the risk of colliding names.
	std::string m_name;
	//! \brief The ID of the module that owns this test.
	module_id m_owning_module_id;
	//! \brief Function that executes the test.
	executor_callback m_executor;
};

}
