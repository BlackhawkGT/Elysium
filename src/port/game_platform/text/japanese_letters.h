#pragma once

namespace japanese_letters {

constexpr int kRows = 21, kColumns = 20;
extern const char16_t kLow[kRows * kColumns + 1];
extern const char16_t kHigh[kRows * kColumns + 1];

// code is a byte of the text, or F8, F9 or FA and the byte after it
inline char16_t of(unsigned code)
{
    const unsigned prefix = code >> 8, byte = code & 0xFF;
    if (prefix == 0) {
        return byte < 0xEA ? kLow[byte] : 0;
    }
    const int place = prefix == 0xF8 || prefix == 0xFA ? 220 + int(byte) : int(byte);
    if (place >= kRows * kColumns) {
        return 0;
    }
    return prefix == 0xF8 ? kLow[place] : kHigh[place];
}

}  // namespace japanese_letters
