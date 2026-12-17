#include "main_disc_image_sectors.h"

/* 0x80018500 */
void BeginDiscImageSector(DiscReadState *state, const MainDiscImageSector *sector)
{
    const uint8_t *source;

    state->skipSector = 0;
    state->header.image.x = sector->image.x;
    state->header.image.y = sector->image.y;
    state->header.image.w = sector->image.w;
    state->header.image.h = sector->image.h;
    state->region.image.x = sector->region.x;
    state->region.image.y = sector->region.y;
    state->region.image.w = sector->region.w;
    state->region.image.h = sector->region.h;
    state->imageHeaderBytes = sector->headerBytes;
    state->imageMode = sector->mode;
    source = BeginDiscDecompression(state, (uint8_t *)MAIN_DISC_IMAGE_BUFFER_ADDRESS, sector->sizeBytes,
                                    (const MainDiscSector *)sector);
    ProcessCompressedDiscImageSector(state, source);
}
