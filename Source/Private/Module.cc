//!
//! @file   Module.cc
//! @author KanjiMachine
//! @brief  Binary module containing tests definitions.
//!

#include "Module.h"

// KM.Common
#include <KM/StringViewUtils.h>

// C++
#include <filesystem>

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
# error "Module::Load() and Module::Unload() require a dynamic linking facility to (un)load binary modules, but the current platform is not supported."
#endif

namespace km::test::detail_test
{
namespace detail_Module
{
static ModuleId s_currentModuleId;

#if MODULE_LOAD_USE_WINAPI
namespace
{
//! @brief Helper class that wraps calls to SetErrorMode in a RAII fashion.
class ErrorModeScope
{
public:
  explicit ErrorModeScope(UINT t_newErrorMode) :
    m_previousErrorMode(::SetErrorMode(t_newErrorMode))
  {
  }

  ~ErrorModeScope()
  {
    ::SetErrorMode(m_previousErrorMode);
  }

private:
  UINT m_previousErrorMode;
};
}
#endif

void* load(char const* t_szModuleFilePath)
{
#if MODULE_LOAD_USE_WINAPI
# if MODULE_LOAD_CYGWIN_WITH_WINAPI
  // Perform conversion from Cygwin path to Windows path, as ::LoadLibraryEx() expects a Windows path.
  ssize_t const pathLength = ::cygwin_conv_path(CCP_POSIX_TO_WIN_A | CCP_ABSOLUTE, t_szModuleFilePath, nullptr, 0);
  if (pathLength < 0)
  {
    // An error occurred.
    return nullptr;
  }

  std::unique_ptr<char[]> const pModuleFileWindowsPath = std::make_unique<char[]>(pathLength);
  if (::cygwin_conv_path(CCP_POSIX_TO_WIN_A | CCP_ABSOLUTE, t_szModuleFilePath, pModuleFileWindowsPath.get(), pathLength) < 0)
  {
    // An error occurred.
    return nullptr;
  }

  // Replace t_szModuleFilePath with the converted one.
  t_szModuleFilePath = pModuleFileWindowsPath.get();
# endif
  // Disable system error dialogs in case of load failure. We don't know if the file we're trying to load is a valid DLL or not.
  ErrorModeScope const loadLibraryScope(::GetErrorMode() | SEM_FAILCRITICALERRORS | SEM_NOOPENFILEERRORBOX);
  // HMODULE is just a pointer.
  return ::LoadLibraryExA(t_szModuleFilePath, NULL, LOAD_LIBRARY_SEARCH_APPLICATION_DIR | LOAD_LIBRARY_SEARCH_DEFAULT_DIRS | LOAD_LIBRARY_SEARCH_DLL_LOAD_DIR | LOAD_LIBRARY_SEARCH_SYSTEM32 | LOAD_LIBRARY_SEARCH_USER_DIRS);
#elif MODULE_LOAD_USE_POSIX_DLFCN
  void* const pHandle = ::dlopen(t_szModuleFilePath, RTLD_LAZY);
  // Clear errors.
  dlerror();
  return pHandle;
#endif
}

void unload(void* t_pHandle)
{
#if MODULE_LOAD_USE_WINAPI
  ErrorModeScope const loadLibraryScope(::GetErrorMode() | SEM_FAILCRITICALERRORS | SEM_NOOPENFILEERRORBOX);
  ::FreeLibrary(static_cast<HMODULE>(t_pHandle));
#elif MODULE_LOAD_USE_POSIX_DLFCN
  ::dlclose(t_pHandle);
  // Clear errors.
  dlerror();
#endif
}
}

Module::Module(ConstStringView t_modulePath) :
  m_path{ std::filesystem::absolute(std::filesystem::path{ t_modulePath.GetConstBeginIterator(), t_modulePath.GetConstEndIterator() }).string() },
  m_pHandle{}
{
}

Module::~Module()
{
  Unload();
}

ModuleId Module::GetCurrentId() noexcept
{
  return detail_Module::s_currentModuleId;
}

ModuleId Module::GetId() const noexcept
{
  return ModuleId{ reinterpret_cast<std::uintptr_t>(this) };
}

ConstStringView Module::GetPath() const noexcept
{
  return toStringView(m_path);
}

bool Module::IsLoaded() const
{
  return m_pHandle != nullptr;
}

void Module::Load(IRunner* t_pRunner)
{
  if (IsLoaded() || m_path.empty())
  {
    return;
  }

  if (t_pRunner)
  {
    t_pRunner->OnBeforeModuleLoad(GetId());
  }

  {
    // Using km::ScopedValue with MSVC and C++17 produces an error and doesn't compile; most probably it's a compiler bug.
    ModuleId const previousModuleId = detail_Module::s_currentModuleId;
    detail_Module::s_currentModuleId = GetId();

    m_pHandle = detail_Module::load(m_path.c_str());

    detail_Module::s_currentModuleId = previousModuleId;
  }

  if (t_pRunner)
  {
    t_pRunner->OnAfterModuleLoad(GetId());
  }
}

void Module::Unload(IRunner* t_pRunner)
{
  if (!IsLoaded())
  {
    return;
  }

  if (t_pRunner)
  {
    t_pRunner->OnBeforeModuleUnload(GetId());
  }

  {
    // Using km::ScopedValue with MSVC and C++17 produces an error and doesn't compile; most probably it's a compiler bug.
    ModuleId const previousModuleId = detail_Module::s_currentModuleId;
    detail_Module::s_currentModuleId = GetId();

    detail_Module::unload(m_pHandle);
    m_pHandle = nullptr;

    detail_Module::s_currentModuleId = previousModuleId;
  }

  if (t_pRunner)
  {
    t_pRunner->OnAfterModuleUnload(GetId());
  }
}
}
