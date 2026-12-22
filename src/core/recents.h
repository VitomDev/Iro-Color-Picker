#pragma once

#include "core/color.h"

#include <filesystem>
#include <vector>

namespace iro {

// The last picked colors, newest first, one "#RRGGBB" per line in a small
// file that stays on this PC. Picking a color again moves it to the front.
class RecentColors {
public:
    static constexpr size_t kMaxColors = 24;

    explicit RecentColors(std::filesystem::path path) : path_(std::move(path)) {}

    std::vector<Rgb> Load() const;
    // False, with the list on disk as it was, if it cannot be read or written.
    bool Add(const Rgb& color);
    // Deletes the file: nothing is left on disk.
    bool Clear();

private:
    // False if there is a file but it cannot be read; none at all is an empty list.
    bool Read(std::vector<Rgb>& colors) const;

    std::filesystem::path path_;
};

}  // namespace iro
