#include "game_platform/screens/menu_words.h"

#include "game_platform/game_prefix.h"

namespace menu_words {

std::u16string_view in_text_language(const Words& words)
{
    return g_englishVersion || words.japanese.empty() ? words.english : words.japanese;
}

std::u16string in_text_language(const Words& words, std::u16string_view inserted)
{
    std::u16string filled(in_text_language(words));
    if (const size_t at = filled.find(u"{}"); at != std::u16string::npos) {
        filled.replace(at, 2, inserted);
    }
    return filled;
}

}  // namespace menu_words
