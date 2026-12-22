#include "core/recents.h"

#include "core/text.h"

#include <windows.h>

#include <algorithm>
#include <fstream>
#include <string>

namespace iro {

bool RecentColors::Read(std::vector<Rgb>& colors) const {
    std::ifstream file(path_, std::ios::binary);
    if (!file) {
        std::error_code error;
        return !std::filesystem::exists(path_, error) && !error;
    }
    std::string line;
    while (colors.size() < kMaxColors && std::getline(file, line)) {
        if (!line.empty() && line.back() == '\r') line.pop_back();
        const auto color = ParseHex(FromUtf8(line));
        if (color && std::find(colors.begin(), colors.end(), *color) == colors.end()) colors.push_back(*color);
    }
    return !file.bad();
}

std::vector<Rgb> RecentColors::Load() const {
    std::vector<Rgb> colors;
    Read(colors);
    return colors;
}

bool RecentColors::Add(const Rgb& color) {
    std::vector<Rgb> colors;
    // Replacing a list that could not be read would lose it.
    if (!Read(colors)) return false;
    colors.erase(std::remove(colors.begin(), colors.end(), color), colors.end());
    colors.insert(colors.begin(), color);
    if (colors.size() > kMaxColors) colors.resize(kMaxColors);

    std::error_code error;
    std::filesystem::create_directories(path_.parent_path(), error);
    // Write a temporary file first so a crash never leaves half a list. Its
    // name is this writer's own: another one could be saving at the same time.
    std::filesystem::path temporary = path_;
    temporary += L"." + std::to_wstring(GetCurrentProcessId()) + L"-" + std::to_wstring(GetCurrentThreadId()) + L".tmp";
    std::ofstream file(temporary, std::ios::binary | std::ios::trunc);
    for (const Rgb& c : colors) file << ToUtf8(Format(c, ColorFormat::Hex)) << '\n';
    // Closing writes what is still buffered, so a full disk only shows here.
    file.close();
    if (file && MoveFileExW(temporary.c_str(), path_.c_str(), MOVEFILE_REPLACE_EXISTING)) return true;
    std::filesystem::remove(temporary, error);
    return false;
}

bool RecentColors::Clear() {
    std::error_code error;
    std::filesystem::remove(path_, error);
    return !error;
}

}  // namespace iro
