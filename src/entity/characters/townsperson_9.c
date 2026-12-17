#include "player_struct.h"
#include "angles.h"
#include "common_unit_work.h"
#include "entity.h"
#include "event_scene.h"
#include "fixed_point.h"
#include "flag_names.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "game_records.h"
#include "geetz_wingtip_trail_work.h"
#include "player_record.h"
#include "scalar_types.h"
#include "scene_entity_functions.h"
#include "state_tables.h"
#include "townsperson.h"
#include "townsperson_floor_bounce.h"
#include "character_functions.h"
#include "sound_names.h"
#include "townsperson_callbacks.h"

/* 0x800E7894 */
void CheckFacingNearbyTarget(Actor *self, TownspersonData *data)
{
    short selfPosition[4], targetPosition[4];
    int angle;
    GetEntityPositionSnapped(self->index, selfPosition);
    GetEntityPositionSnapped(data->lookTarget, targetPosition);
    if (GetDistanceXZShort(selfPosition, targetPosition) < 512) {
        angle = GetHeadingToShort(targetPosition, selfPosition);
        angle = ShortestAngleDelta12(self->rotation.heading, angle);
        if ((uint32_t)(angle + 256) < ANGLE_45)
            data->lookMode = 5;
    }
}

/* 0x800EC8B0 */
int MoveAndBounceOffFloor(Actor *self, uint32_t heading)
{
    if (TOWNSPERSON_YOSYONKE_A_DATA(self)->contact & 4) {
        self->velocity.y = -self->velocity.y >> 1;
        self->velocity.z >>= 1;
        self->rotation.pitch = 0;
        self->airborne = 1;
        PlaySoundAt(SOUND_BOUNCE_OFF_FLOOR, &self->position.coordinates);
        return 1;
    }
    MovePositionAtHeading(&self->position.coordinates, heading, 0, self->velocity.y, self->velocity.z);
    self->velocity.y += self->acceleration.y;
    return 0;
}

/* 0x800E8B48 */
int IsTouchedEntityPlayer(Actor *self)
{
    return GetEntityPool(self->touchedEntity->index) == 0;
}

/* 0x800E84DC */
void Townsperson_WatchPlayerWhileNear(Actor *self)
{
    TownspersonData *data = TOWNSPERSON_DATA(self);
    Player *player = &g_player;
    int distance, angle;
    /* Dead code - this stack space is never used. */
    uint8_t unused[8];
    if (!self->phase) {
        self->animation = 0;
        if (!(self->spawn.settings.spawnSetting2 & 0x20))
            data->lookMode = 1;
        else
            data->lookMode = 2;
        data->behavior = TOWNSPERSON_CHECK_COLLISION;
        ENTITY_START_PHASE(self, 1);
    }
    if (data->lookHoldTimer)
        data->lookHoldTimer = 60;
    distance = GetEntityDistance((struct EntityBody *)self, (struct EntityBody *)player);
    angle = GetHeadingTo(&player->position.coordinates, &self->position.coordinates);
    angle = ShortestAngleDelta12(self->rotation.heading, angle);
    if (distance > 384 || (uint32_t)(angle + 640) > 1280) {
        data->lookHoldTimer = 0;
        Townsperson_ChooseInitialState(self);
    }
}

/* 0x800E77BC */
void Townsperson_WalkAndLookAround(Actor *self)
{
    /* Dead code - this stack space is never used. */
    uint8_t unused[16];
    EntityBody *player = &g_playerEntity;
    TownspersonData *data = TOWNSPERSON_DATA(self);
    g_townspersonWalkPhases[self->phase](self);
    if (data->lookTarget)
        CheckFacingNearbyTarget(self, data);
    else if (data->lookMode == 5)
        PickRandomRouteTurn(self);
    if (GetEntityDistance((EntityBody *)self, player) < 256) {
        int angle = GetHeadingTo(&player->position.coordinates, &self->position.coordinates);
        angle = ShortestAngleDelta12(self->rotation.heading, angle);
        if ((uint32_t)(angle + ANGLE_45) < ANGLE_90) {
            self->step = 3;
            ENTITY_RESET_PHASE(self);
        }
    }
}
