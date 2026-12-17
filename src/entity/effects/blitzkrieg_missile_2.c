#include "ps1_libgte.h"
#include "hit_record.h"
#include "entity_model_parts.h"

#include "angles.h"
#include "animation_playback.h"
#include "blitzkrieg_missile_functions.h"
#include "entity.h"
#include "fixed_point.h"
#include "flag_names.h"
#include "game_functions.h"
#include "game_globals.h"
#include "packet_tags.h"
#include "player.h"
#include "player_struct.h"
#include "scalar_types.h"
#include "scene_objects.h"
#include "struct_copies.h"
#include "world_units.h"
#include "blitzkrieg_missile_aim.h"
#include "game_macros.h"
#include "blitzkrieg_linked_missile.h"

/* 0x800F9F6C */
void BlitzkriegMissile_AddHitSphere(SceneObject *self)
{
    BlitzkriegMissileData *data = (BlitzkriegMissileData *)&self->data;
    data->hitData.hit.x = *(uint16_t *)&self->position.components.x.parts.units;
    data->hitData.hit.z = *(uint16_t *)&self->position.components.z.parts.units;
    data->hitData.hit.flags = 0;
    g_workPoint.parts.x = *(uint16_t *)&self->position.components.x.parts.units;
    g_workPoint.parts.y = *(uint16_t *)&self->position.components.y.parts.units;
    g_workPoint.parts.z = *(uint16_t *)&self->position.components.z.parts.units;
    g_blitzkriegMissileData = data;
    AddHitSphere(&g_workPoint.point.x, &g_blitzkriegMissileData->hitData.hit, (uint32_t)self->index << 24 | 0x600008,
                 (int)*(signed char *)&self->spawn.settings.spawnSetting | (HIT_ATTACK | HIT_KNOCKDOWN | HIT_BODY));
}

/* Uses the GTE version of the rotation routine. */
/* 0x800F9D40 */
void BlitzkriegMissile_HomeInOnPlayer(SceneObject *self)
{
    Player *player = &g_player;
    short roll;
    int turn;
    EntityPosition target;
    target.x.value = player->position.coordinates.x.value;
    target.y.value = player->position.coordinates.y.value - WORLD_UNITS(128);
    target.z.value = player->position.coordinates.z.value;
    switch (self->phase) {
        case 0:
            g_blitzkriegMissileLinkedData->homingAge = 0;
            self->velocity.z = -1536;
            self->pitchSpeed = 32;
            self->turnSpeed = 32;
            self->phase++;
        case 1:
            g_blitzkriegMissileLinkedData->homingAge++;
            if (g_blitzkriegMissileLinkedData->homingAge < 96) {
                TurnEntityToward((EntityBody *)self, GetHeadingTo(&target, &self->position.coordinates),
                                 self->turnSpeed);
                TurnBlitzkriegMissileToward(self, GetPitchTo(&self->position.coordinates, &target) + ANGLE_180,
                                            *(short *)&self->pitchSpeed);
            }
            g_blitzkriegMissileLinkedData->linkedRotation.pitch = self->rotation.pitch;
            turn = ShortestAngleDelta12(self->previousRotation.heading, self->rotation.heading);
            if (turn > 0) {
                g_blitzkriegMissileLinkedData->linkedRotation.roll += 16;
            } else if (turn < 0) {
                g_blitzkriegMissileLinkedData->linkedRotation.roll -= 16;
            } else {
                roll = g_blitzkriegMissileLinkedData->linkedRotation.roll;
                if (roll > 0) {
                    g_blitzkriegMissileLinkedData->linkedRotation.roll = roll - 64;
                } else if (roll < 0) {
                    g_blitzkriegMissileLinkedData->linkedRotation.roll = roll + 64;
                }
            }
            if (g_blitzkriegMissileLinkedData->linkedRotation.roll > 256) {
                g_blitzkriegMissileLinkedData->linkedRotation.roll = 256;
            } else if (g_blitzkriegMissileLinkedData->linkedRotation.roll < -256) {
                g_blitzkriegMissileLinkedData->linkedRotation.roll = -256;
            }
            RotMatrixYXZ_gte((SVECTOR *)&g_blitzkriegMissileLinkedData->linkedRotation, &self->matrix);
            MoveEntityByRotation((EntityBody *)self, 0, 0, self->velocity.z);
            if (g_blitzkriegMissileLinkedData->homingAge > 128) {
                if (g_blitzkriegMissileLinkedData->homingAge > 144) {
                    g_blitzkriegMissileLinkedData->linkedSpawnValue = 0;
                    ENTITY_START_STATE(self, 2);
                    return;
                }
                g_blitzkriegMissileLinkedData->linkedSpawnValue -= 10;
            }
    }
}

/* Uses the GTE version of the rotation routine. */
/* 0x800F9A5C */
void BlitzkriegMissile_AimFromParentPart(SceneObject *self)
{
    EntityPosition target;
    PartPosition *partPosition;
    short heading;
    switch ((signed char)self->spawn.settings.spawnSetting3) {
        default: {
            Player *player = &g_player;
            target.x.value = player->position.coordinates.x.value;
            target.y.value = player->position.coordinates.y.value - WORLD_UNITS(128);
            target.z.value = player->position.coordinates.z.value;
            if ((signed char)self->spawn.settings.spawnSetting2 != 0) {
                self->rotation.pitch = -ANGLE_45;
                g_blitzkriegMissileLinkedData->linkedRotation.pitch = -ANGLE_45;
                heading = GetHeadingTo(&target, &self->position.coordinates) - ANGLE_90;
                self->rotation.heading = heading;
                g_blitzkriegMissileLinkedData->linkedRotation.roll = 0;
            } else {
                self->rotation.pitch = ANGLE_45;
                g_blitzkriegMissileLinkedData->linkedRotation.pitch = ANGLE_45;
                heading = GetHeadingTo(&target, &self->position.coordinates) + ANGLE_90;
                self->rotation.heading = heading;
                g_blitzkriegMissileLinkedData->linkedRotation.roll = 0;
            }
            self->rotation.pitch = GetPitchTo(&self->position.coordinates, &target) + ANGLE_180;
            RotMatrixYXZ_gte((SVECTOR *)&g_blitzkriegMissileLinkedData->linkedRotation, &self->matrix);
            g_blitzkriegMissileLinkedData->linkedSpawnValue = 160;
            self->step = 1;
            ENTITY_RESET_PHASE(self);
            return;
        }
        case 0:
            if (g_blitzkriegMissileLinkedData->linkedSpawnValue < 160) {
                g_blitzkriegMissileLinkedData->linkedSpawnValue += 3;
                if (g_blitzkriegMissileLinkedData->linkedSpawnValue > 160) {
                    g_blitzkriegMissileLinkedData->linkedSpawnValue = 160;
                }
            }
            if ((signed char)self->spawn.settings.spawnSetting2 != 0) {
                partPosition = GetModelPartPosition(g_blitzkriegMissileLinkedData->hitData.linked.parent, 2);
                *(MatrixCopy *)&self->matrix =
                    *(MatrixCopy *)GetModelPartMatrix(g_blitzkriegMissileLinkedData->hitData.linked.parent, 2);
                g_workPoint.point.x = -160;
            } else {
                partPosition = GetModelPartPosition(g_blitzkriegMissileLinkedData->hitData.linked.parent, 3);
                *(MatrixCopy *)&self->matrix =
                    *(MatrixCopy *)GetModelPartMatrix(g_blitzkriegMissileLinkedData->hitData.linked.parent, 3);
                g_workPoint.point.x = 160;
            }
            g_workPoint.point.y = 0;
            g_workPoint.point.z = 0;
            g_workVector.x = g_workVector.y = g_workVector.z = 32768;
            ScaleMatrix(&self->matrix, &g_workVector);
            ApplyMatrixSV(&self->matrix, &g_workPoint.point, &g_blitzkriegRotatedPoint);
            self->position.components.x.value = (partPosition->x + g_blitzkriegRotatedPoint.x) << 16;
            self->position.components.y.value = (partPosition->y + g_blitzkriegRotatedPoint.y) << 16;
            self->position.components.z.value = (partPosition->z + g_blitzkriegRotatedPoint.z) << 16;
            break;
    }
}
