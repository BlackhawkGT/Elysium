#include "player_record.h"
#include "struct_copies.h"
#include "player_struct.h"
#include "angles.h"
#include "game_globals.h"
#include "game_functions.h"
#include "entity.h"
#include "entity_allocators.h"
#include "entity_model_parts.h"

/* 0x800F477C */
uint8_t *BolaShared_FireShotAtPlayerFromOffset(Actor *self, int aimTurn, short *muzzle, int shotKind)
{
    short heading;
    PartPosition *modelPartPosition;
    SceneObject *shot;
    int pitch;
    short target[3];
    LongVector rotatedMuzzle;
    /* Dead code - this stack space is never used. */
    uint8_t unused[16];
    EntityBody *player = &g_playerEntity;

    modelPartPosition = GetModelPartPosition(self, 5);
    shot = CreateStageObject();
    if (shot != 0) {
        shot->flags = 3;
        shot->type = 0xe;
        shot->variant = shotKind;
        heading = self->rotation.heading + aimTurn;
        shot->rotation.heading = heading;
        RotateVectorY(&rotatedMuzzle, heading, (int)*muzzle << 4, (int)muzzle[1] << 4, (int)muzzle[2] << 4);
        shot->position.components.x.parts.units = (rotatedMuzzle.x >> 16) + (uint16_t)modelPartPosition->x;
        shot->position.components.y.parts.units = (rotatedMuzzle.y >> 16) + (uint16_t)modelPartPosition->y;
        shot->position.components.z.parts.units = (rotatedMuzzle.z >> 16) + (uint16_t)modelPartPosition->z;
        target[0] = player->position.components.x.parts.units;
        target[1] = (uint16_t)player->position.components.y.parts.units - 150;
        target[2] = player->position.components.z.parts.units;
        pitch = GetPitchToShort(&modelPartPosition->x, target) + ANGLE_180 & ANGLE_MASK;
        if (pitch < ANGLE_180) {
            if (pitch > 256) {
                pitch = 256;
            }
        } else if (pitch < 3840) {
            pitch = -256;
        }
        shot->rotation.pitch = pitch;
    }
    return (uint8_t *)shot;
}
