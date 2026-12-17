#include "ps1_libgte.h"
#include "entity.h"
#include "extending_beam_work.h"
#include "flag_names.h"
#include "extending_beam_work_views.h"
#include "game_functions.h"
#include "scalar_types.h"
#include "extending_beam_styles.h"
#include "game_globals.h"
#include "hit_record.h"
#include "models_misc.h"
#include "player_struct.h"
#include "effect_functions.h"
#include "game_macros.h"
#include "state_tables.h"
#include "entity_dispatch.h"

/* 0x800F8C98 */
void ExtendingBeam_ShrinkStrip(Model *self)
{
    ExtendingBeamWork *work = BEAM_WORK(self);
    if (work->size > 0)
        work->size -= 2;
    else
        RemoveModel(self);
    DrawStripHead(self);
    DrawStripSegments(self);
}

/* 0x800F8A1C */
void ExtendingBeam_ExtendStrip(Model *self)
{
    ExtendingBeamWork *work = BEAM_WORK(self);
    Player *player;
    BeamStack stack;
    self->spawn.spawnSettings += self->velocity.z;
    if ((int32_t)self->spawn.spawnSettings > EFFECT_MODEL_DATA(self)->extra.beamLength) {
        self->spawn.spawnSettings = EFFECT_MODEL_DATA(self)->extra.beamLength;
        if ((self->variant & 0xf0) != 0) {
            MoveEntityByRotation((EntityBody *)self, 0, 0, self->velocity.z * -16);
        }
    }
    DrawStripHead(self);
    DrawStripSegments(self);
    player = &g_player;
    work->hit.flags = 0;
    work->hit.x = player->position.components.x.parts.units;
    work->hit.z = player->position.components.z.parts.units;
    if (g_extendingBeamStyles[self->variant & 0xf].harmless == 0) {
        stack.start.x = self->position.components.x.parts.units;
        stack.start.y = self->position.components.y.parts.units;
        stack.start.z = self->position.components.z.parts.units;
        stack.playerPoint.x = player->position.components.x.parts.units;
        stack.playerPoint.y = player->position.components.y.parts.units - 88;
        stack.playerPoint.z = player->position.components.z.parts.units;
        RotMatrixYXZ((SVECTOR *)(((ExtendingBeamModel *)self)->rotation.angles), &stack.matrix);
        if (IsInFacingBox((short *)&stack.start, (short *)&stack.playerPoint, (unsigned short *)&stack.matrix,
                          (uint16_t)self->spawn.values.spawnValue,
                          g_extendingBeamStyles[self->variant & 0xf].hitRadius) != 0) {
            stack.start.x = player->position.components.x.parts.units;
            stack.start.y = player->position.components.y.parts.units - 88;
            stack.start.z = player->position.components.z.parts.units;
            AddHitSphere(&stack.start.x, &work->hit,
                         ((uint32_t)self->index << 24 | HIT_CLASS_ENEMY_ATTACK) |
                             (uint32_t)(g_extendingBeamStyles[self->variant & 0xf].hitRadius >> 2),
                         self->subPhase | 0x180000);
        }
    }
    if ((self->variant & 0x80) != 0) {
        if (work->timeLeft != 0) {
            work->timeLeft--;
        } else {
            self->state = 2;
        }
    }
    if (self->variant == 0) {
        stack.savedPosition = self->position.coordinates;
        MoveEntityByRotation((EntityBody *)self, 0, 0, 49152);
        MoveLoopingSound(work->soundHandle, &self->position.coordinates, 0);
        self->position.coordinates = stack.savedPosition;
    }
}

/* 0x800FDA38 */
ExtendingBeamStyle g_extendingBeamStyles[3] = {
    { { 0x00FF2020, 0x00FF0000 }, { 0x00FF8000, 0x00FF0000 }, 3072, 0, 256, 64, 48, 0, 48, 0 },
    { { 0x00FF2020, 0x00FF0000 }, { 0x00FF8000, 0x00FF0000 }, 4608, 0, 192, 256, 20, 0, 96, 0 },
    { { 0, 64 }, { 0x00C080F0, 0x00100030 }, 352, 0, 64, 96, 16, 1, 0, 0 },
};

extern ModelFunc g_extendingBeamStates[];

/* 0x800F88BC */
void UpdateExtendingBeam(Model *self)
{
    ENTITY_HANDLER(self, g_extendingBeamStates, state)(self);
}
