#include "ps1_libgte.h"
#include "entity.h"
#include "entity_model_parts.h"
#include "founder_statue_carry.h"
#include "founder_statue_work.h"
#include "game_functions.h"
#include "game_macros.h"
#include "libgte.h"
#include "player.h"
#include "player_struct.h"
#include "struct_copies.h"
#include "flag_names.h"

/* 0x800F75E4 */
void KimotomaFounderStatue_RideOnCarrier(Model *self)
{
    int hit;
    EntityMatrix *matrix;
    MatrixCopy *partMatrix;
    PartPosition *partPosition;
    hit = KimotomaFounderStatue_ApplyDamage(self);
    switch (hit) {
        case 0:
            self->spawn.owner->spawn.settings.spawnSetting4 &= ~2;
            break;
        case -1:
            if ((self->spawn.owner->spawn.settings.spawnSetting3 & 2) == 0) {
                g_founderStatueData->flags |= 1;
                self->spawn.owner->spawn.settings.spawnSetting4 |= 3;
                ENTITY_START_STATE(self, 2);
                self->flags &= ~ENTITY_VISIBLE;
                SetGameFlag(FLAG_KIMOTOMA_FOUNDER_STATUE_BROKEN);
            }
            return;
        case 1:
            self->spawn.owner->spawn.settings.spawnSetting4 |= 2;
            if ((short)self->maxLife >> 1 > self->life && (g_founderStatueData->flags & 4) == 0) {
                g_founderStatueData->flags |= 4;
                self->spawn.owner->spawn.settings.spawnSetting4 |= 4;
            }
            break;
    }
    partMatrix = GetModelPartMatrix(self->spawn.owner, 0);
    matrix = &self->matrix;
    *(MatrixCopy *)&matrix->rotation = *partMatrix;
    scaleVector.x = 4096 << (3 - g_mapScaleShift);
    scaleVector.y = 4096 << (3 - g_mapScaleShift);
    scaleVector.z = 4096 << (3 - g_mapScaleShift);
    ScaleMatrix(matrix, &scaleVector);
    ApplyMatrixSV(matrix, &g_founderStatueCarryPoint, &rotatedCarry);
    partPosition = GetModelPartPosition(self->spawn.owner, 0);
    self->position.components.x.value = (partPosition->x + rotatedCarry.x) << (16 - g_mapScaleShift);
    self->position.components.y.value = (partPosition->y + rotatedCarry.y) << (16 - g_mapScaleShift);
    self->position.components.z.value = (partPosition->z + rotatedCarry.z) << (16 - g_mapScaleShift);
    if ((g_founderStatueData->flags & 1) == 0 && (self->spawn.owner->spawn.settings.spawnSetting3 & 2) == 0) {
        SetKimotomaFounderStatueHitSphere(self);
        return;
    }
    g_founderStatueData->hit.flags = 0;
}
