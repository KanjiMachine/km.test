//!
//! @file   Module.h
//! @author KanjiMachine
//! @brief  Binary module containing tests definitions.
//!

#pragma once

// C++
#include <string>
#include <string_view>

namespace km::test
{
//! @brief Abstraction of a binary module containing tests definitions.
class Module
{
public:
  Module(std::string_view t_moduleFilePath = {});
  Module(Module const&) = delete;
  Module(Module&&) noexcept;
  ~Module();

  Module& operator=(Module const&) = delete;
  Module& operator=(Module&&) noexcept;

  //! @brief Load the given module.
  //! @param t_moduleFilePath Absolute path to the module to load.
  void Load(std::string_view t_moduleFilePath);

  //! @brief Unload the given module.
  void Unload();

  //! @return true if this represents a valid loaded module, false otherwise.
  bool IsValid() const { return (!m_path.empty() && (m_pHandle != nullptr)); }

  //! @return The absolute path of the loaded module; an empty string if invalid.
  std::string_view GetPath() const { return m_path; }

  explicit operator bool() const { return IsValid(); }

private:
  //! @brief Absolute path to the module file. The format is platform-specific.
  std::string m_path;
  //! @brief Platform-specific module handle.
  void* m_pHandle;
};

}
