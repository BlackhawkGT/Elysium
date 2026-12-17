#pragma once
#include <filesystem>
#include <string_view>

// Text in UTF-8, as SDL gives it, which Windows would read in its code page as a plain string
inline std::filesystem::path utf8_path(std::string_view text)
{
    return std::filesystem::path(std::u8string(text.begin(), text.end()));
}
