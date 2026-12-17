#ifndef MML2_BLADE_ARM_WALL_FLASH_H
#define MML2_BLADE_ARM_WALL_FLASH_H

#include "energy_blast_glow.h"
#include "entity.h"

typedef struct ShrinkingRingUnitData {
    uint16_t size;
    uint16_t sizeStep;
    uint8_t colorStep;
    uint8_t _05[11];
} ShrinkingRingUnitData;

#pragma pack(push, 2)
typedef struct TwoWordCopy {
    uint32_t a;
    uint32_t b;
} TwoWordCopy;
#pragma pack(pop)

#define SHRINKING_RING_UNIT_DATA(e) ((ShrinkingRingUnitData *)&(e)->data)

void BladeArmWallFlash_ShrinkAndDraw(Unit *self);
void BuildBladeArmWallFlashColors(unsigned int *colors, unsigned int step);
void DrawEnergyBlastGlow(Unit *self, EnergyBlastGlowData *data);

#endif
