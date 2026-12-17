#include "ps1_libgpu.h"
#include "libgpu.h"
#include "main_state_words.h"

/* 0x80019398 */
void LoadDiscImageBlock(DiscReadState *state, unsigned long *pixels)
{
    if (state->region.image.h > state->imageBlock.h) {
        LoadImage(&state->imageBlock, pixels);
        state->imageBlock.y += state->imageBlock.h;
        state->region.image.h -= state->imageBlock.h;
    } else {
        state->imageBlock.h = state->region.image.h;
        LoadImage(&state->imageBlock, pixels);
        state->control.bytes.sectorActive = 0;
    }
}
