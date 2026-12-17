#include "main_disc_sector_transfer.h"

/* 0x80019140 */
void IgnoreDiscSector(DiscReadState *state, const MainDiscSector *sector)
{
}

/* 0x80019188 */
void IgnoreDiscSector2(DiscReadState *state, const MainDiscSector *sector)
{
}

/* 0x80019670 */
uint32_t DecodeDiscSector(MainDiscCopyState *copy, const uint16_t *source, uint32_t count)
{
    return DecompressDiscData(copy, source, count);
}
