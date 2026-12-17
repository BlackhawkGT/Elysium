#pragma once
// Reads a text file of "name = value" lines, as settings.txt and controls.txt are written. Blank lines and lines that
// start with # are skipped.
#include <istream>
#include <string>

namespace name_value_lines {

inline std::string trim(const std::string& text)
{
    const size_t first = text.find_first_not_of(" \t\r");
    const size_t last = text.find_last_not_of(" \t\r");
    return first == std::string::npos ? std::string() : text.substr(first, last - first + 1);
}

struct Line {
    int number;
    std::string name, value;
    bool has_equals;
};

// Hands each line to `use`, which answers false to stop. Answers whether it got through all of them.
template <class Use>
bool read(std::istream& in, Use use)
{
    int number = 0;
    for (std::string text; std::getline(in, text);) {
        ++number;
        text = trim(text);
        if (text.empty() || text[0] == '#') {
            continue;
        }
        const size_t equals = text.find('=');
        const bool has_equals = equals != std::string::npos;
        const Line line{number, trim(text.substr(0, equals)), has_equals ? trim(text.substr(equals + 1)) : std::string(),
                        has_equals};
        if (!use(line)) {
            return false;
        }
    }
    return true;
}

}  // namespace name_value_lines
