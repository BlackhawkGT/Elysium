#ifndef MML2_MAIN_DISC_IMAGE_HEADER_H
#define MML2_MAIN_DISC_IMAGE_HEADER_H
#include "main_disc_image_sectors.h"
extern uint32_t g_vramStagingDirtyRows;
void BeginDirectDiscImageSector(DiscReadState *state, const MainDiscImageSector *sector);
#endif
