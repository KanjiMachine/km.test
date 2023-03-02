//!
//! @file   Module.h
//! @author KanjiMachine
//! @brief  Binary module containing tests definitions.
//!

#pragma once

#include "System.h"

// KM.Common
#include <KM/StringView.h>

// C++
#include <string>

namespace km::test::detail_test
{
//! @brief Abstraction of a binary module containing tests definitions.
//! Module IDs are tied to the object's identity, so this class is neither copyable nor movable.
class Module
{
public:
  Module(ConstStringView t_modulePath);
  Module(Module const&) = delete;
  Module(Module&&) = delete;
  ~Module();

  //! @brief Get the ID of this module.
  //! @return The ID of this module.
  ModuleId GetId() const noexcept;

  //! @return The absolute path of the loaded module; an empty string if invalid.
  ConstStringView GetPath() const noexcept;

  //! @return true if this represents a valid loaded module, false otherwise.
  bool IsLoaded() const;

  //! @brief Load this module.
  //! @param t_moduleFilePath Absolute path to the module to load.
  void Load();

  //! @brief Unload this module.
  void Unload();

  Module& operator=(Module const&) = delete;
  Module& operator=(Module&&) = delete;

private:
  //! @brief Absolute path to the module file. The format is platform-specific.
  std::string m_path;
  //! @brief Platform-specific module handle.
  void* m_pHandle;
};

}
