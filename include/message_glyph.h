#ifndef MML2_MESSAGE_GLYPH_H
#define MML2_MESSAGE_GLYPH_H

#define WINDOW_GLYPH_CODE(p)                                                                         \
    ((uint32_t)(uint8_t)((p)->shade << 4 | (p)->color) << 19 | ((uint16_t)(p)->penY & 0x1ff) << 10 | \
     ((uint16_t)(p)->penX & 0x3ff))

#endif
