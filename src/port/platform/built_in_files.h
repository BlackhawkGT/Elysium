#pragma once
// The files built into the program (shader source, fonts, icon, launcher menu images and sounds, subtitles).
// Each file's bytes are followed by a 0 past its size, so a text file is also a C string.
#include <cstdint>
#include <span>
#include <string_view>
#include <vector>

namespace built_in_files {

struct File {
    std::string_view path;  // such as "fonts/Inter-SemiBold.ttf" or "subtitles/en/xa02_37.json"
    std::span<const uint8_t> bytes;
};

// Empty when the program has no such file
std::span<const uint8_t> find(std::string_view path);
// The files whose path starts with `folder` ("subtitles/en/")
std::vector<File> in_folder(std::string_view folder);

}  // namespace built_in_files
