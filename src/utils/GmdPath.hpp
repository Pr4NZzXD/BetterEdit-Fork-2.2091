#pragma once

#include <asp/fs/fs.hpp>
#include <asp/fs/std.hpp>
#include <filesystem>

// hjfod.gmd-api still takes std::filesystem::path, while Geode v6 uses
// asp::fs::Path everywhere else. All calls into gmd-api go through this helper,
// so if gmd-api is ever updated to asp::fs::Path only this function has to change
namespace be {
    inline std::filesystem::path gmdPath(asp::fs::PathView path) {
        return asp::fs::Path(path).toStdPath().unwrapOrDefault();
    }
}
