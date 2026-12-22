#pragma once
// The game's text in sharp letters (BIZ UDPGothic) in place of its font's glyphs, in the US version's text. Each piece
// of a line goes into the game frame's list as one packet (game_display::kMessageText) and is laid out at each frame.
#include <stdint.h>

#ifdef __cplusplus
#include <string>

namespace message_text {

// Called at the start of each frame the game builds, since a piece of text is built within one frame
void new_frame();
// Sharp letters, or the game's own glyphs
void use_sharp_letters(bool on);
// The framed message box whose text the game draws until end_window, with where its text starts and its edges across
void begin_window(int text_x, int left, int right, int rows);
void end_window();
// Draws a piece of text at its packet, for each frame
void draw(const uint32_t* packet, uint32_t length);
// The piece in words, for the drawing report
std::string describe(const uint32_t* packet, uint32_t length);
// A text from the game's tables (a name in a list), drawn at each frame with its first glyph at (x, y), in the
// glyphs' palette and shade. A text wider than `room` pixels is narrowed evenly, and 0 is no limit.
void draw_line(float x, float y, const uint8_t* text, uint32_t palette, uint32_t shade, float room = 0);

// A text from the game's tables in Unicode, without its readings
std::u16string words(const uint8_t* text);

}  // namespace message_text

extern "C" {
#endif

// Takes a letter of the game's text from its glyph output, with the glyph word, its code's place in the text, its width
// and the frame's layer. 0 when the font's own glyph is to be drawn.
int AddMessageLetter(uint32_t glyph, const uint8_t* text, int advance, uint8_t layer);
// The same for a small glyph of a reading above a kanji, by its code less 0x50
int AddMessageReading(uint32_t glyph, uint32_t index, uint8_t layer);
// How the game lays out the text it draws next (ParseMessageScriptSegment). 2 ends it where the game's ends and 3
// centers it where the game's is centered. 0 is for the rest.
void SetMessageTextAlignment(int alignment);

#ifdef __cplusplus
}
#endif
