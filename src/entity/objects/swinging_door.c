#include "angles.h"
#include "callbacks_entity.h"
#include "common_model_functions.h"
#include "entity.h"
#include "entity_dispatch.h"
#include "fixed_point.h"
#include "flag_names.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "models_misc.h"
#include "player_struct.h"
#include "random.h"
#include "scalar_types.h"
#include "sound_names.h"
#include "spread_buster_spark.h"
#include "stage_sparks.h"
#include "struct_copies.h"
#include "wrapped_weapon_updates.h"

/* 0x800D153C */
void SwingingDoor_Init(Model *self)
{
    Player *player = &g_player;
    short quadrant;
    short dx;
    short dz;
    if (AttachEntityModelVariant(self, &self->variant) == 0) {
        RemoveModel(self);
        return;
    }
    if (self->spawn.settings.spawnSetting == 0) {
        quadrant = (player->rotation.heading & ANGLE_MASK) >> 10;
        dx = g_swingingDoorSines[quadrant] * 80 + g_swingingDoorSines[quadrant + 1] * 64;
        dz = g_swingingDoorSines[quadrant + 1] * 80 - g_swingingDoorSines[quadrant] * 64;
        self->position.components.x.parts.units += dx;
        self->position.components.z.parts.units += dz;
        self->rotation.roll = 0;
        self->rotation.pitch = 0;
        self->rotation.heading = (uint16_t)(player->rotation.heading + ANGLE_180) & ANGLE_MASK;
        SWINGING_DOOR_DATA(self)->openAngle = 0;
        SWINGING_DOOR_DATA(self)->closedHeading = self->rotation.heading;
    }
    SAVE_PREVIOUS_FACING(self);
    self->previousPosition = self->position.coordinates;
    ENTITY_START_STATE(self, 1);
}

/* 0x800D184C */
void SwingingDoor_Remove(Model *self)
{
    RemoveModel(self);
}

/* 0x800D1660 */
void SwingingDoor_Swing(Model *self)
{
    Player *player = &g_player;
    uint8_t step;
    short openAngle;
    uint32_t heading;
    EntityPosition target;
    step = self->step;
    switch (step) {
        case 0:
            break;
        case 1:
            if (self->phase == 0) {
                PlaySoundAt(SOUND_SWINGING_DOOR_OPEN, 0);
                self->phase++;
            }
            target.x.value = ((int)player->partPositions[4].x * 65536) >> g_mapScaleShift;
            target.y.value = ((int)player->partPositions[4].y * 65536) >> g_mapScaleShift;
            target.z.value = ((int)player->partPositions[4].z * 65536) >> g_mapScaleShift;
            heading = GetHeadingTo(&self->position.coordinates, &target);
            openAngle = 960 - ((uint16_t)heading & 0x3ff);
            if (openAngle > SWINGING_DOOR_DATA(self)->openAngle) {
                SWINGING_DOOR_DATA(self)->openAngle = openAngle;
                self->rotation.heading = SWINGING_DOOR_DATA(self)->closedHeading - openAngle & ANGLE_MASK;
            }
            break;
        case 2:
            self->turnSpeed += self->turnAcceleration;
            SWINGING_DOOR_DATA(self)->openAngle += self->turnSpeed;
            if (SWINGING_DOOR_DATA(self)->openAngle < 0) {
                SWINGING_DOOR_DATA(self)->openAngle = 0;
                if (self->subPhase == 0) {
                    self->turnSpeed = -(self->turnSpeed >> 1);
                    self->turnAcceleration = (int16_t)self->turnAcceleration * 7;
                    PlaySoundAt(SOUND_SWINGING_DOOR_SHUT, 0);
                    self->subPhase++;
                } else {
                    self->step = 0;
                }
            }
            self->rotation.heading =
                SWINGING_DOOR_DATA(self)->closedHeading - SWINGING_DOOR_DATA(self)->openAngle & ANGLE_MASK;
            break;
        case 3:
            self->turnSpeed += self->turnAcceleration;
            SWINGING_DOOR_DATA(self)->openAngle += self->turnSpeed;
            self->rotation.heading =
                SWINGING_DOOR_DATA(self)->closedHeading - SWINGING_DOOR_DATA(self)->openAngle & ANGLE_MASK;
            if (self->turnSpeed < 0) {
                self->step = 2;
                self->turnSpeed = 0;
                *(int16_t *)&self->turnAcceleration = -3;
                return;
            }
            break;
    }
}

extern ModelFunc g_swingingDoorStates[];

/* 0x800D1500 */
void UpdateSwingingDoor(Model *self)
{
    ENTITY_HANDLER(self, g_swingingDoorStates, state)(self);
}
