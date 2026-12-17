#pragma once
/* What the game's text code tells the sharp letters drawn over it */
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif
/* Takes a letter of the text to draw in sharp letters; 0 when the font's own glyph is to be drawn */
int AddMessageLetter(uint32_t glyph, const uint8_t *text, int advance, uint8_t layer);
int AddMessageReading(uint32_t glyph, uint32_t index, uint8_t layer);
/* How the text drawn next is laid out (ParseMessageScriptSegment's alignment), so sharp letters stay centered */
void SetMessageTextAlignment(int alignment);
#ifdef __cplusplus
}
#endif
