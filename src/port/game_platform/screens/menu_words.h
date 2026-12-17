#pragma once
// The words of the options page and the controls screen in the text's language
#include <string>
#include <string_view>

namespace menu_words {

// The import's messages that ask for another disc, which the options page shows and the table of translations holds
inline constexpr std::u16string_view kOtherVersion = u"This version is unsupported: please import the US or Japanese version.";
inline constexpr std::u16string_view kEuropeanVersion =
    u"The European version is unsupported: please import the US or Japanese version.";
inline constexpr std::u16string_view kModifiedDisc = u"This disc is modified: please import a copy of the original disc.";
inline constexpr std::u16string_view kLostVoices =
    u"This image has lost the voices: please import a BIN/CUE copy of the disc.";
inline constexpr std::u16string_view kDamagedImage = u"This disc image is damaged: please copy the disc again.";

// The Japanese words for `english` while the text is Japanese and they are translated, else `english` itself
std::u16string_view in_text_language(std::u16string_view english);
// The same, with {} in the words replaced by `inserted`
std::u16string in_text_language(std::u16string_view english, std::u16string_view inserted);

}  // namespace menu_words
