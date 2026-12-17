#include "platform/built_in_files.h"

namespace built_in_files {

// One for each group the build writes
extern const std::span<const File> k_shaders;
extern const std::span<const File> k_fonts;
extern const std::span<const File> k_icon;
extern const std::span<const File> k_menu;
extern const std::span<const File> k_subtitles;

namespace {

const std::span<const File>* const k_groups[] = {&k_shaders, &k_fonts, &k_icon, &k_menu, &k_subtitles};

}  // namespace

std::span<const uint8_t> find(std::string_view path)
{
    for (const std::span<const File>* group : k_groups) {
        for (const File& file : *group) {
            if (file.path == path) {
                return file.bytes;
            }
        }
    }
    return {};
}

std::vector<File> in_folder(std::string_view folder)
{
    std::vector<File> found;
    for (const std::span<const File>* group : k_groups) {
        for (const File& file : *group) {
            if (file.path.starts_with(folder)) {
                found.push_back(file);
            }
        }
    }
    return found;
}

}  // namespace built_in_files
