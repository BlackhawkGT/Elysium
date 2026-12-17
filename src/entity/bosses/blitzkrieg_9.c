#include "ps1_libgte.h"
#include "blitzkrieg_calls.h"
#include "struct_copies.h"
#include "audio_state.h"
#include "blitzkrieg.h"
#include "common_unit_work.h"
#include "drache_ships.h"
#include "effects_small.h"
#include "entity.h"
#include "entity_helpers.h"
#include "fixed_point.h"
#include "flag_names.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "geetz_wingtip_trail_work.h"
#include "midosu.h"
#include "player.h"
#include "player_views.h"
#include "random.h"
#include "scalar_types.h"
#include "state_tables.h"
#include "world_units.h"
#include "blitzkrieg_spot_tables.h"
#include "blitzkrieg_work.h"
#include "callbacks_entity.h"
#include "model_animation.h"
#include "player_position_words.h"
#include "sera.h"
#include "servbot_mole.h"
#include "stage_data.h"
#include "weapon_functions.h"
#include "world_functions.h"
#include "zimmerman_glyde_gun.h"
#include "angles.h"
#include "sound_names.h"

/* 0x800F42AC */
void Blitzkrieg_MoveWithSharedLevel(Actor *self)
{
    EntityPosition soundSpot;
    uint32_t random;
    if (TestEntityMapCollision(self) != 0 || IsInCellArea(&self->position.coordinates, &g_blitzkriegArenaCells) == 0) {
        g_blitzkriegData->cloaking = 1;
    } else {
        g_blitzkriegData->cloaking = 0;
    }
    Blitzkrieg_StepSharedLevel(self);
    self->position.components.y.value += (uint32_t)(int32_t)g_blitzkriegData->cloakLevel << 16;
    Blitzkrieg_ClampSpeed(self);
    if ((self->flags & ENTITY_VISIBLE) != 0) {
        g_workPoint.parts = MakeHeadingVectorXZ(self->rotation.heading, 128);
        random = NEXT_RANDOM2();
        g_workPoint.parts.x =
            (random & 0x1f) + (uint16_t)(self->position.components.x.parts.units - 32) + g_workPoint.parts.x;
        g_workPoint.parts.z =
            ((random >> 5) & 0x1f) + (uint16_t)(self->position.components.z.parts.units - 32) + g_workPoint.parts.z;
        Blitzkrieg_SpawnSmokePuffType7(self, (unsigned int *)&g_workPoint);
    }
    if (g_blitzkriegData->soundTimer == 0) {
        soundSpot.x.value = self->position.components.x.value;
        soundSpot.y.value = 0;
        soundSpot.z.value = self->position.components.z.value;
        PlaySoundAt(SOUND_BLITZKRIEG_UNDERGROUND_RUMBLE, &soundSpot);
        g_blitzkriegData->soundTimer = 18;
    } else {
        g_blitzkriegData->soundTimer--;
    }
    if ((g_blitzkriegData->statusData.status & BLITZKRIEG_DEFEATED) != 0) {
        self->step = 13;
        ENTITY_RESET_PHASE(self);
    }
}

/* 0x800EB6A0 */
void Midosu_CirclePlayer(Actor *self)
{
    EntityPosition *position;
    int heading;
    int headingOffset;
    int distance;
    int value;
    uint32_t random;
    ShortVector here;
    MidosuData *data = MIDOSU_DATA(self);
    Player *player = &g_player;

    if (self->phase == 0) {
        data->behaviorFlags = 0;
        self->animation = 0;
        data->animationFrame = 0;
        *(int *)&self->velocity = 0;
        self->velocity.z = -128;
        data->timer = 60 - (NEXT_RANDOM2() & 0x1f);
        data->moveHeading = 0;
        self->phase = 1;
    }
    if ((self->animationPose & 0xf) == 0) {
        PlaySoundAt(SOUND_MIDOSU_SWIM, &self->position.coordinates);
    }
    position = &self->position.coordinates;
    self->acceleration.x =
        (*(rcossin_tbl + (*(short *)&self->spawn.settings.spawnSetting3 & 0xfff) * 2 + 1) * 0x400 >> 12) +
        player->position.components.x.parts.units;
    self->acceleration.y = player->position.components.y.parts.units;
    self->acceleration.z = (rcossin_tbl[(*(short *)&self->spawn.settings.spawnSetting3 & 0xfff) * 2] * 0x400 >> 12) +
                           player->position.components.z.parts.units;
    here.x = self->position.components.x.parts.units;
    here.y = self->position.components.y.parts.units;
    here.z = self->position.components.z.parts.units;
    ORIGINAL_STACK_PAIR(0x1F800370, ORIGINAL_STACK_HALVES(here.y, here.x), OriginalActorAddress(self)); /* original stack */
    heading = GetHeadingTo(&player->position.coordinates, position);
    TurnEntityToward((struct EntityBody *)self, heading, 64);
    if (data->moveHeading != 0) {
        data->moveHeading--;
        heading = GetHeadingToShort(&self->acceleration.x, &here.x);
        MovePositionAtHeading(position, heading - 1024, 0, 0, self->velocity.z);
    } else if ((data->status & 3) != 0) {
        data->moveHeading = 128;
    } else {
        distance = GetDistanceXZShort(&self->acceleration.x, &here.x);
        if (distance > 512) {
            value = -128;
        } else {
            value = (distance >= 384) - 1 & 0x80;
        }
        if (data->moveHeading < 0) {
            data->moveHeading = 0;
        } else {
            data->moveHeading -= 64;
        }
        heading = GetHeadingToShort(&self->acceleration.x, &here.x);
        headingOffset = value + 1024;
        MovePositionAtHeading(&self->position.coordinates, heading + headingOffset, 0, 0, self->velocity.z);
    }
    if (data->timer == 0) {
        if (((signed char)self->animationStatus & ANIMATION_FINISHED) != 0) {
            random = NEXT_RANDOM2();
            value = random & 7;
            if (value < 4) {
                self->step = 2;
            } else if (value < 6) {
                self->step = 1;
            } else {
                data->timer = 60 - (NEXT_RANDOM2() & 0x1f);
                return;
            }
            ENTITY_RESET_PHASE(self);
        }
    } else {
        data->timer--;
    }
    if ((player->status & (PLAYER_NUMB | PLAYER_ON_ELECTRIC_FLOOR)) != 0) {
        self->step = 3;
        ENTITY_RESET_PHASE(self);
    }
    if ((signed char)self->spawn.settings.spawnSetting == 0) {
        ENTITY_START_STATE(self, 2);
    }
}

/* 0x800F1C0C */
void Blitzkrieg_MoveToLeapSpot(Actor *self)
{
    /* Dead code - this stack space is never used. */
    uint8_t unused[8];
    EntityPosition soundSpot;
    ResidualVector heading;
    uint32_t random;
    self->position.components.y.value = WORLD_UNITS(155);
    switch (self->phase) {
        case 0:
            g_blitzkriegData->soundTimer = 0;
            g_blitzkriegData->statusData.status &= ~(BLITZKRIEG_HIT | BLITZKRIEG_PICKING_RANDOM_SPOTS);
            self->animation = 0xf;
            self->headPitchData.speedLimit = -896;
            self->acceleration.z = -144;
            self->velocity.y = 0;
            self->acceleration.y = 0;
            self->turnSpeed = 768;
            self->phase++;
        case 1:
            if (Blitzkrieg_MoveTowardTargetPoint(self) != 0) {
                if ((g_blitzkriegData->statusData.status & BLITZKRIEG_SURFACE_AT_SPOT) != 0) {
                    g_blitzkriegData->statusData.status &= ~BLITZKRIEG_SURFACE_AT_SPOT;
                    self->step = 3;
                } else {
                    self->rotation.heading = g_blitzkriegData->moveHeading;
                    switch (g_blitzkriegData->spotDistance) {
                        case 0:
                            self->step = 7;
                            break;
                        case 1:
                            self->step = 8;
                            break;
                        case 2:
                            self->step = 9;
                            break;
                    }
                }
                ENTITY_RESET_PHASE(self);
            }
            break;
    }
    g_blitzkriegData->cloaking = 1;
    Blitzkrieg_StepSharedLevel(self);
    self->position.components.y.value += (uint32_t)(int32_t)g_blitzkriegData->cloakLevel << 16;
    Blitzkrieg_ClampSpeed(self);
    if ((self->flags & ENTITY_VISIBLE) != 0) {
        heading = MakeHeadingVectorXZ(self->rotation.heading, 128);
        g_workPoint.parts = heading;
        random = NEXT_RANDOM2();
        g_workPoint.parts.x =
            (random & 0x1f) + (uint16_t)(self->position.components.x.parts.units - 32) + g_workPoint.parts.x;
        g_workPoint.parts.z =
            ((random >> 5) & 0x1f) + (uint16_t)(self->position.components.z.parts.units - 32) + g_workPoint.parts.z;
        Blitzkrieg_SpawnSmokePuffType7(self, (unsigned int *)&g_workPoint);
    }
    if (g_blitzkriegData->soundTimer == 0) {
        soundSpot.x.value = self->position.components.x.value;
        soundSpot.y.value = 0;
        soundSpot.z.value = self->position.components.z.value;
        PlaySoundAt(SOUND_BLITZKRIEG_UNDERGROUND_RUMBLE, &soundSpot);
        g_blitzkriegData->soundTimer = 18;
    } else {
        g_blitzkriegData->soundTimer--;
    }
    if ((g_blitzkriegData->statusData.status & BLITZKRIEG_DEFEATED) != 0) {
        self->step = 13;
        ENTITY_RESET_PHASE(self);
    }
}

/* 0x800F15EC */
void Blitzkrieg_ApproachPlayerPlatform(Actor *self)
{
    /* Dead code - this stack space is never used. */
    uint8_t unused[24];
    self->position.components.y.value = WORLD_UNITS(155);
    switch (self->phase) {
        case 0:
            if (TestEntityMapCollision((EntityBody *)self) != 0 ||
                IsInCellArea(&self->position.coordinates, &g_blitzkriegArenaCells) == 0) {
                g_blitzkriegData->cloaking = 1;
                g_blitzkriegData->cloakLevel = 240;
            } else {
                g_blitzkriegData->cloaking = 0;
                g_blitzkriegData->cloakLevel = 0;
            }
            g_blitzkriegData->soundTimer = 0;
            g_blitzkriegData->statusData.status &= ~BLITZKRIEG_HIT;
            self->animation = 0xf;
            self->headPitchData.speedLimit = -896;
            self->acceleration.z = -144;
            self->velocity.y = 0;
            self->acceleration.y = 0;
            self->turnSpeed = 128;
            self->phase++;
            break;
        case 1:
            g_workPoint.point.x = self->position.components.x.parts.units;
            g_workPoint.point.y = 0;
            g_workPoint.point.z = self->position.components.z.parts.units;
            if (g_blitzkriegData->statusData.status & BLITZKRIEG_NEAR_PLAYER_AREA_CENTER) {
                MoveEntityLocal((struct EntityBody *)self, 0, 0, self->velocity.z);
                g_workPoint.point.x = self->position.components.x.parts.units;
                g_workPoint.point.y = 0;
                g_workPoint.point.z = self->position.components.z.parts.units;
                if (GetDistanceXZShort(&g_workPoint.point.x, &g_blitzkriegAreaCenters[g_blitzkriegData->playerArea].x) >
                    1536) {
                    g_workVector.x = self->position.components.x.parts.units -
                                     g_blitzkriegAreaCenters[g_blitzkriegData->playerArea].x;
                    g_workVector.y = 0;
                    g_workVector.z = self->position.components.z.parts.units -
                                     g_blitzkriegAreaCenters[g_blitzkriegData->playerArea].z;
                    VectorNormal(&g_workVector, &g_workDirection);
                    self->position.components.x.value =
                        (g_blitzkriegAreaCenters[g_blitzkriegData->playerArea].x << 16) + g_workDirection.x * 0x6000;
                    self->position.components.z.value =
                        (g_blitzkriegAreaCenters[g_blitzkriegData->playerArea].z << 16) + g_workDirection.z * 0x6000;
                    self->rotation.heading =
                        GetHeadingToShort(&g_workPoint.point.x,
                                          &g_blitzkriegAreaCenters[g_blitzkriegData->playerArea].x) -
                        1024;
                    self->step = 5;
                    ENTITY_RESET_PHASE(self);
                }
            } else {
                TurnEntityToward((struct EntityBody *)self, g_blitzkriegData->headingToPlayer, self->turnSpeed);
                MoveEntityLocal((struct EntityBody *)self, 0, 0, self->velocity.z);
                g_workPoint.point.x = self->position.components.x.parts.units;
                g_workPoint.point.y = 0;
                g_workPoint.point.z = self->position.components.z.parts.units;
                if (GetDistanceXZShort(&g_workPoint.point.x,
                                       &g_blitzkriegAreaCenters[g_blitzkriegData->playerArea].x) <= 1536) {
                    g_workVector.x = self->position.components.x.parts.units -
                                     g_blitzkriegAreaCenters[g_blitzkriegData->playerArea].x;
                    g_workVector.y = 0;
                    g_workVector.z = self->position.components.z.parts.units -
                                     g_blitzkriegAreaCenters[g_blitzkriegData->playerArea].z;
                    VectorNormal(&g_workVector, &g_workDirection);
                    self->position.components.x.value =
                        (g_blitzkriegAreaCenters[g_blitzkriegData->playerArea].x << 16) + g_workDirection.x * 0x6000;
                    self->position.components.z.value =
                        (g_blitzkriegAreaCenters[g_blitzkriegData->playerArea].z << 16) + g_workDirection.z * 0x6000;
                    self->rotation.heading =
                        GetHeadingToShort(&g_workPoint.point.x,
                                          &g_blitzkriegAreaCenters[g_blitzkriegData->playerArea].x) -
                        1024;
                    self->step = 5;
                    ENTITY_RESET_PHASE(self);
                }
            }
            break;
    }
    if (!(g_blitzkriegData->statusData.status & BLITZKRIEG_PLAYER_OFF_FLOOR)) {
        self->animation = 0xf;
        self->step = 2;
        ENTITY_RESET_PHASE(self);
    }
    Blitzkrieg_MoveWithSharedLevel(self);
}
