#include "angles.h"
#include "callbacks_entity.h"
#include "drache_ships.h"
#include "effects_small.h"
#include "entity.h"
#include "event_scene_views.h"
#include "fixed_point.h"
#include "flag_names.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "hit_record.h"
#include "menu_data.h"
#include "model_state_views.h"
#include "models_misc.h"
#include "models_props.h"
#include "otomarn_turn_rates.h"
#include "player_position_words.h"
#include "player_views.h"
#include "random.h"
#include "reaverbot_functions.h"
#include "scalar_types.h"
#include "scene_spawn_helpers.h"
#include "shop_menu.h"
#include "stage_data.h"
#include "struct_copies.h"
#include "trig_table.h"
#include "weapon_functions.h"
#include "world_functions.h"
#include "world_units.h"
#include "wrapped_weapon_updates.h"

/* 0x80104264 */
void Otomarn_RunSwimSteps(Model *self)
{
    OtomarnData *data;
    int hit;
    int k;
    uint32_t seed;
    signed char turnTimer;
    HeadingVector vector;
    self->previousPosition = self->position.coordinates;
    SAVE_PREVIOUS_FACING(self);
    self->tint = ENTITY_TINT_NORMAL;
    data = (OtomarnData *)&self->data;
    g_otomarnSwimSteps[self->step](self);
    self->velocity.y += self->acceleration.y;
    self->velocity.z += self->acceleration.z;
    if (self->step != 2) {
        turnTimer = --self->spawn.settings.spawnSetting3;
        if (turnTimer < 16) {
            self->rotation.heading += ((SineEntry *)g_sinTable64)[turnTimer].v >> 4;
        }
        if ((signed char)self->spawn.settings.spawnSetting3 == 0) {
            self->spawn.settings.spawnSetting3 = 64;
            seed = NEXT_RANDOM2();
            self->spawn.settings.spawnSetting4 = (seed & 0x1f) - 0x10;
        }
    }
    MovePositionAtHeading(&self->position.coordinates, data->heading, 0, -self->velocity.y, -self->velocity.z);
    if (TestEntityMapCollision(self) < 0) {
        k = MoveEntityWithMapCollision((struct EntityBody *)self);
        if (k & COLLISION_WALL) {
            vector.angles.pitch = 0;
            vector.angles.heading = data->heading;
            vector.angles.roll = 0;
            ReflectAnglesOnCollision(&vector.angles, k);
            data->heading = vector.angles.heading;
        }
    }
    hit = data->hit.flags;
    k = 0;
    if (hit & HIT_FROM_PLAYER) {
        k = hit & HIT_DAMAGE;
        self->tint = ENTITY_TINT_FLASH;
        self->velocity.z = -g_otomarnSpeeds[self->variant];
    }
    if (k != 0) {
        if (self->step != 2) {
            MODEL_PHASE_PAIR(self) += k;
        }
        if (AddEntityLife(self, -k) != 0) {
            data->spawner->spawn.settings.spawnSetting &= ~(1 << (self->variant + 4));
            self->state = 4;
            return;
        }
    }
    if (hit & HIT_KNOCKDOWN) {
        data->spawner->spawn.settings.spawnSetting &= ~(1 << (self->variant + 4));
        self->state = 4;
        return;
    }
    if (hit & HIT_TOUCH) {
        self->velocity.z = -g_otomarnSpeeds[self->variant];
    }
    if (self->travelHeadingData.timer != 0) {
        self->travelHeadingData.timer--;
    } else if (CheckShieldArmBlockAndSpawnFlash((struct EntityBody *)self, 64) != 0) {
        self->velocity.z = -g_otomarnSpeeds[self->variant];
        self->travelHeadingData.timer = 4;
    }
    if (TryPlayerLiftEntity(self, 0) != 0) {
        ENTITY_START_STATE(self, 3);
        self->rotation.roll = 0;
    }
    data->hit.flags = 0;
    data->hit.x = self->previousPosition.x.parts.units;
    data->hit.z = self->previousPosition.z.parts.units;
    vector.point.x = self->position.components.x.parts.units;
    vector.point.y = self->position.components.y.parts.units;
    vector.point.z = self->position.components.z.parts.units;
    AddHitSphere(&vector.point.x, &data->hit, (uint32_t)self->index << 24 | (HIT_NO_LOCK_ON | 0x400010),
                 (HIT_BODY | 2));
}

/* 0x801045C8 */
void Otomarn_Wander(Model *self)
{
    uint16_t waitTime;
    uint32_t seed;
    OtomarnData *data = OTOMARN_DATA(self);
    if (data->turnHeading == 0) {
        data->heading += (signed char)self->spawn.settings.spawnSetting4;
    }
    if (data->heading >= ANGLE_180) {
        data->heading -= ANGLE_360;
    }
    if (data->heading < -ANGLE_180) {
        data->heading += ANGLE_360;
    }
    self->rotation.heading = data->heading;
    if (g_playerPosY.parts.units >= -128) {
        self->step = 1;
    } else {
        if (*(short *)&self->phase >= (short)self->maxLife >> 2) {
            ENTITY_RESET_PHASE(self);
            self->step = 2;
        }
    }
    if (data->turnHeading == 0) {
        if (self->velocity.z < g_otomarnSpeeds[self->variant]) {
            self->acceleration.z = 16;
        } else {
            self->acceleration.z = 0;
            self->velocity.z = g_otomarnSpeeds[self->variant];
        }
    }
    self->spawn.values.spawnValue--;
    if (self->spawn.values.spawnValue == 0) {
        if (data->turnHeading == 0) {
            seed = g_randomSeed;
            data->turnHeading = 1;
            self->velocity.z = 0;
            waitTime = ((g_randomSeed = ((seed * 2 + (seed >> 31) + 1) ^ RANDOM_SEED_XOR)) & 1) * 60 + 30;
            waitTime += (uint16_t)self->variant * 4;
            self->spawn.values.spawnValue = waitTime;
            return;
        }
        data->turnHeading = 0;
        self->spawn.values.spawnValue = ((NEXT_RANDOM2() & 1) + 1) * 60;
        self->velocity.z = g_otomarnSpeeds[self->variant];
    }
}

/* 0x801047B8 */
void Otomarn_ChasePlayer(Model *self)
{
    OtomarnData *data = OTOMARN_DATA(self);
    Player *player = &g_player;
    signed char turnRate;
    short heading;
    short currentHeading;
    short targetHeading;
    short headingDelta;
    EntityPosition aimPoint;
    EntityPosition position;
    aimPoint.x.value = player->position.components.x.value;
    aimPoint.y.value = player->position.components.y.value - WORLD_UNITS(128);
    aimPoint.z.value = player->position.components.z.value;
    position.x.value = self->position.components.x.value;
    position.y.value = self->position.components.y.value;
    position.z.value = self->position.components.z.value;
    heading = GetHeadingTo(&aimPoint, &position);
    data->turnHeading = heading;
    if (heading >= ANGLE_180) {
        data->turnHeading = heading - ANGLE_360;
    }
    turnRate = g_otomarnTurnRates[self->variant];
    self->spawn.settings.spawnSetting4 = turnRate;
    currentHeading = data->heading;
    targetHeading = data->turnHeading;
    headingDelta = currentHeading - targetHeading;
    if (headingDelta >= ANGLE_180) {
        headingDelta -= ANGLE_360;
    }
    if (headingDelta < -ANGLE_180) {
        headingDelta += ANGLE_360;
    }
    if (headingDelta >= (short)turnRate) {
        data->heading = currentHeading - (short)turnRate;
    } else if (headingDelta <= -turnRate) {
        data->heading = currentHeading + (short)turnRate;
    } else {
        data->heading = targetHeading;
    }
    if (data->heading >= ANGLE_180) {
        data->heading -= ANGLE_360;
    }
    if (data->heading < -ANGLE_180) {
        data->heading += ANGLE_360;
    }
    self->rotation.heading = data->heading;
    if (self->velocity.z < g_otomarnSpeeds[self->variant]) {
        self->acceleration.z = 16;
    } else {
        self->acceleration.z = 0;
        self->velocity.z = g_otomarnSpeeds[self->variant];
    }
    if (aimPoint.y.parts.units < -128) {
        data->turnHeading = 0;
        NEXT_RANDOM2();
        self->spawn.values.spawnValue = ((g_randomSeed & 1) + 1) * 60;
        self->velocity.z = g_otomarnSpeeds[self->variant];
        self->acceleration.z = 0;
        self->spawn.settings.spawnSetting4 = 0;
        self->step = 0;
        return;
    }
    if (*(short *)&self->phase >= (short)self->maxLife >> 2) {
        ENTITY_RESET_PHASE(self);
        self->step = 2;
    }
}

/* 0x80107580 */
int16_t g_otomarnSpeeds[4] = { 256, 192, 192, 256 };
