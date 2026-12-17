#include "main_resource_bits.h"

/* 0x80046010 */
void SetStageFlag(uint32_t index)
{
    if (index != 0) {
        g_gameplayState.stageFlags[index >> 5] |= STAGE_FLAG_BIT(index & 31);
    }
}

/* 0x8004604C */
void ClearStageFlag(uint32_t index)
{
    if (index != 0) {
        g_gameplayState.stageFlags[index >> 5] &= ~STAGE_FLAG_BIT(index & 31);
    }
}

/* 0x8004608C */
int IsStageFlagSet(uint32_t index)
{
    return (g_gameplayState.stageFlags[index >> 5] & STAGE_FLAG_BIT(index & 31)) != 0;
}
