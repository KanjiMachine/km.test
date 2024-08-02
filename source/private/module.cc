//!
//! \file   module.cc
//! \author KanjiMachine
//! \brief  Binary module containing tests definitions.
//!

#include "module.h"

// C++
#include <filesystem>

// km.common
#include <km/scoped_value.h>
#include <km/string_view_utils.h>

// Platform-specific includes
#if MODULE_LOAD_USE_WINAPI
// WinApi implementation
# include <Windows.h>
# if MODULE_LOAD_CYGWIN_WITH_WINAPI
// Cygwin with WinApi
#  include <sys/cygwin.h>
# endif
#elif MODULE_LOAD_USE_POSIX_DLFCN
// POSIX implementation
# include <dlfcn.h>
#else
# error "module::load() and module::unload() require a dynamic linking facility to (un)load binary modules, but the current platform is not supported."
#endif

namespace km::test::detail_test
{

namespace detail_module
{

static module_id current_module_id;

#if MODULE_LOAD_USE_WINAPI
namespace
{

//! \brief Helper class that wraps calls to SetErrorMode in a RAII fashion.
class error_mode_scope
{
public:
	explicit error_mode_scope(UINT t_new_error_mode) :
		m_previous_error_mode(::SetErrorMode(t_new_error_mode))
	{
	}

	~error_mode_scope()
	{
		::SetErrorMode(m_previous_error_mode);
	}

private:
	UINT m_previous_error_mode;
};

}
#endif

void* load(char const* t_module_file_path)
{
#if MODULE_LOAD_USE_WINAPI

# if MODULE_LOAD_CYGWIN_WITH_WINAPI

	// Perform conversion from Cygwin path to Windows path, as ::LoadLibraryEx() expects a Windows path.
	::ssize_t const path_length = ::cygwin_conv_path(CCP_POSIX_TO_WIN_A | CCP_ABSOLUTE, t_module_file_path, nullptr, 0);
	if (path_length < 0)
	{
		// An error occurred.
		return nullptr;
	}

	std::unique_ptr<char[]> const module_file_windows_path = std::make_unique<char[]>(path_length);
	if (::cygwin_conv_path(CCP_POSIX_TO_WIN_A | CCP_ABSOLUTE, t_module_file_path, module_file_windows_path.get(), path_length) < 0)
	{
		// An error occurred.
		return nullptr;
	}

	// Replace t_module_file_path with the converted one.
	t_module_file_path = module_file_windows_path.get();

# endif

	// Disable system error dialogs in case of load failure. We don't know if the file we're trying to load is a valid DLL or not.
	error_mode_scope const load_library_scope(::GetErrorMode() | SEM_FAILCRITICALERRORS | SEM_NOOPENFILEERRORBOX);
	// HMODULE is just a pointer.
	return ::LoadLibraryExA(t_module_file_path, NULL, LOAD_LIBRARY_SEARCH_APPLICATION_DIR | LOAD_LIBRARY_SEARCH_DEFAULT_DIRS | LOAD_LIBRARY_SEARCH_DLL_LOAD_DIR | LOAD_LIBRARY_SEARCH_SYSTEM32 | LOAD_LIBRARY_SEARCH_USER_DIRS);

#elif MODULE_LOAD_USE_POSIX_DLFCN

	void* const handle = ::dlopen(t_module_file_path, RTLD_LAZY);
	// Clear errors.
	dlerror();
	return handle;

#endif
}

void unload(void* t_handle)
{
#if MODULE_LOAD_USE_WINAPI

	error_mode_scope const load_library_scope(::GetErrorMode() | SEM_FAILCRITICALERRORS | SEM_NOOPENFILEERRORBOX);
	::FreeLibrary(static_cast<HMODULE>(t_handle));

#elif MODULE_LOAD_USE_POSIX_DLFCN

	::dlclose(t_handle);
	// Clear errors.
	dlerror();

#endif
}

}

module::module(const_string_view t_module_path) :
	m_path{ std::filesystem::absolute(std::filesystem::path{ t_module_path.begin(), t_module_path.end() }).string() },
	m_handle{}
{
}

module::~module()
{
	unload();
}

module_id module::get_current_id() noexcept
{
	return detail_module::current_module_id;
}

module_id module::get_id() const noexcept
{
	return module_id{ reinterpret_cast<std::uintptr_t>(this) };
}

const_string_view module::get_path() const noexcept
{
	return to_string_view(m_path);
}

bool module::is_loaded() const
{
	return m_handle != nullptr;
}

void module::load(runner* t_runner)
{
	if (is_loaded() || m_path.empty())
	{
		return;
	}

	if (t_runner)
	{
		t_runner->on_before_module_load(get_id());
	}

	{
		auto const change_current_module = make_scoped_value(detail_module::current_module_id, get_id());
		m_handle = detail_module::load(m_path.c_str());
	}

	if (t_runner)
	{
		t_runner->on_after_module_load(get_id());
	}
}

void module::unload(runner* t_runner)
{
	if (!is_loaded())
	{
		return;
	}

	if (t_runner)
	{
		t_runner->on_before_module_unload(get_id());
	}

	{
		auto const change_current_module = make_scoped_value(detail_module::current_module_id, get_id());
		detail_module::unload(m_handle);
		m_handle = nullptr;
	}

	if (t_runner)
	{
		t_runner->on_after_module_unload(get_id());
	}
}

}
