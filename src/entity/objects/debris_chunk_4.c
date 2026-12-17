#include "angles.h"
#include "entity.h"
#include "entity_allocators.h"
#include "models_misc.h"
#include "random.h"

/* 0x800F6E44 */
void DebrisChunk_SpawnFallingChunks(Model *self)
{
    Model *pieceModel;
    Unit *pieceUnit;
    short size;
    short headingStart;
    short i;
    uint32_t variantSeed;
    uint32_t firstSeed;
    uint32_t secondSeed;
    uint32_t thirdSeed;
    uint32_t puffSeed;
    int xOffset;
    int zOffset;
    headingStart = DEBRIS_CHUNK_DATA(self)->heading - ANGLE_45;
    for (i = 0; i < 4; i++) {
        pieceModel = CreateStageModel();
        if (pieceModel != 0) {
            pieceModel->flags = 1;
            pieceModel->type = 0x20;
            pieceModel->spawnFlags |= 2;
            variantSeed = NEXT_RANDOM2();
            pieceModel->variant = (variantSeed & 1) + 2;
            firstSeed = g_randomSeed;
            xOffset = ((firstSeed >> 1) & 0xff) - 128;
            pieceModel->position.components.x.value = (self->position.components.x.parts.units - xOffset) << 16;
            zOffset = ((firstSeed >> 9) & 0xff) - 128;
            pieceModel->position.components.z.value = (self->position.components.z.parts.units - zOffset) << 16;
            pieceModel->velocity.y = -1536 - ((firstSeed >> 18) & 0x3ff);
            secondSeed = NEXT_RANDOM2();
            pieceModel->velocity.z = -608 - (secondSeed & 0x1ff);
            size = pieceModel->scale.x = pieceModel->scale.y = pieceModel->scale.z = ((secondSeed >> 9) & 0x7ff) + 5120;
            pieceModel->position.components.y.value = (self->position.components.y.parts.units + -64 * (1 << i) +
                                                       ((secondSeed >> 20) & 0xf) - (short)(size >> 6))
                                                      << 16;
            pieceModel->acceleration.y = 192;
            thirdSeed = NEXT_RANDOM2();
            pieceModel->rotation.heading = ((thirdSeed & 0x3ff) + headingStart) & ANGLE_MASK;
            pieceModel->spawn.settings.spawnSetting = 0;
        }
    }
    for (i = 0; i < 8; i++) {
        pieceUnit = CreateCommonUnit();
        if (pieceUnit != 0) {
            pieceUnit->flags = 1;
            pieceUnit->type = 0;
            pieceUnit->spawnFlags |= 5;
            pieceUnit->variant = 3;
            puffSeed = NEXT_RANDOM2();
            pieceUnit->position.x = self->position.components.x.parts.units + 128 - (puffSeed & 0xff);
            pieceUnit->position.y = self->position.components.y.parts.units - ((puffSeed >> 8) & 0xff);
            pieceUnit->position.z = self->position.components.z.parts.units + 128 - ((puffSeed >> 16) & 0xff);
            pieceUnit->spawn.values.spawnValue = ((puffSeed >> 24) & 0x1f) + 256;
        }
    }
}
