#include "ps1_libgte.h"
#include "callbacks_entity.h"
#include "character_functions.h"
#include "dialogue_event.h"
#include "entity.h"
#include "fixed_point.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "object_functions.h"
#include "random.h"
#include "scalar_types.h"
#include "state_tables.h"
#include "townsperson.h"
#include "townsperson_data.h"
#include "townsperson_bump_response.h"
#include "cached_player_position.h"
#include "effects_small.h"
#include "reaverbot_functions.h"
#include "scene_entity_functions.h"
#include "weapon_functions.h"
#include "world_functions.h"
#include "townsperson_callbacks.h"
int AudioSequenceReturnZero(struct Actor *self);


/* 0x800E8968 */
void Townsperson_InitMotion(Actor *self)
{
    self->velocity.x = 0;
    self->velocity.y = 0;
    self->velocity.z = 0;
    self->turnSpeed = 0;
    switch (self->spawn.settings.spawnSetting2 & 7) {
        case 0:
        case 1:
        case 2:
        case 3:
            self->animation = 1;
            self->velocity.z = -g_pokteTownspersonMotions[self->variant].walkSpeed;
            self->turnSpeed = g_pokteTownspersonMotions[self->variant].turnSpeed;
            return;
        case 4:
        case 5:
        case 6:
        case 7:
            self->animation = 2;
            self->velocity.z = -g_pokteTownspersonMotions[self->variant].runSpeed;
            self->turnSpeed = g_pokteTownspersonMotions[self->variant].turnSpeed * 2;
            return;
    }
}

/* 0x800E8C0C */
void Townsperson_TurnHeadTowardPoint(Actor *self, TownspersonData *data, short *point)
{
    int turn;
    int heading;
    heading =
        ratan2(self->position.components.x.parts.units - point[0], self->position.components.z.parts.units - point[2]);
    turn = ShortestAngleDelta12(self->rotation.heading, heading);
    if (turn > 768) {
        turn = 768;
    }
    if (turn < -768) {
        turn = -768;
    }
    data->headTiltData.tilt.goalTurn = turn >> 4;
}

/* 0x800E8C28 */
void Townsperson_NinoHangar_LookByMode(Actor *self)
{
    EntityPosition unusedPosition;
    ShortVector target;
    TownspersonData *data = TOWNSPERSON_DATA(self);
    /* Dead code - these position values are never read. */
    unusedPosition.x.value = data->lookX * 0x10000;
    unusedPosition.z.value = data->lookX * 0x10000;
    target.x = data->lookX;
    target.z = data->lookZ;
    switch (data->lookMode) {
        case 1:
            data->headTiltData.tilt.goalTilt = 0;
            data->headTiltData.tilt.goalTurn = 0;
            break;
        case 2:
            GetEntityPositionSnapped(0, &target.x);
            Townsperson_TurnHeadTowardPoint(self, data, &target.x);
            Townsperson_TiltTowardTargetHeight(self, data, &target.x);
            return;
        /* Any look mode above 2 compiles the same here. */
        case 3:
            break;
    }
}

/* 0x800E8B30 */
void Townsperson_NinoHangar_WaitAfterBump(Actor *self)
{
    EntityBody *partner;
    uint32_t result;
    TownspersonData *data = TOWNSPERSON_DATA(self);
    partner = data->partner;
    if (self->phase == 0) {
        self->animation = 0;
        if ((partner->airborne != 0) || (partner->index == 0)) {
            data->lookMode = 2;
        }
        data->behavior = 6;
        data->timer = 30;
        ENTITY_START_PHASE(self, 1);
    }
    if (self->touchedEntity != 0) {
        /* Some stages turn off bump reactions with a helper that always returns zero. */
        result = AudioSequenceReturnZero(self);
        if (result != 0) {
            data->partner = self->touchedEntity;
            ENTITY_RESET_PHASE(self);
        }
    }
    if (data->timer != 0) {
        data->timer--;
    }
    if (data->timer == 0) {
        result = GetEntityDistance((EntityBody *)self, partner);
        if (384 < result) {
            data->lookHoldTimer = 0;
            self->step = 1;
            ENTITY_RESET_PHASE(self);
        }
    }
}

/* 0x800EF3DC */
TownspersonMotion g_pokteTownspersonMotions[74] = {
    /* 0 */ { 80, 80, 24, 96 },
    /* 1 */ { 64, 64, 24, 96 },
    /* 2 */ { 64, 64, 24, 96 },
    /* 3 */ { 64, 64, 24, 96 },
    /* 4 */ { 64, 64, 24, 96 },
    /* 5 */ { 80, 80, 24, 96 },
    /* 6 */ { 64, 64, 24, 96 },
    /* 7 */ { 64, 64, 24, 96 },
    /* 8 */ { 64, 64, 24, 96 },
    /* 9 */ { 64, 64, 24, 96 },
    /* 10 */ { 48, 184, 24, 96 },
    /* 11 */ { 64, 64, 24, 96 },
    /* 12 */ { 64, 64, 24, 96 },
    /* 13 */ { 64, 64, 24, 96 },
    /* 14 */ { 64, 64, 24, 96 },
    /* 15 */ { 64, 64, 24, 96 },
    /* 16 */ { 80, 80, 24, 96 },
    /* 17 */ { 128, 128, 32, 96 },
    /* 18 */ { 128, 128, 32, 96 },
    /* 19 */ { 64, 64, 24, 96 },
    /* 20 */ { 64, 64, 24, 96 },
    /* 21 */ { 80, 80, 24, 96 },
    /* 22 */ { 64, 64, 24, 96 },
    /* 23 */ { 72, 72, 24, 96 },
    /* 24 */ { 72, 72, 24, 96 },
    /* 25 */ { 64, 64, 24, 96 },
    /* 26 */ { 64, 64, 24, 96 },
    /* 27 */ { 64, 64, 24, 96 },
    /* 28 */ { 64, 64, 24, 96 },
    /* 29 */ { 64, 64, 24, 96 },
    /* 30 */ { 64, 64, 24, 96 },
    /* 31 */ { 32, 64, 24, 96 },
    /* 32 */ { 80, 80, 24, 96 },
    /* 33 */ { 128, 80, 32, 96 },
    /* 34 */ { 128, 128, 32, 96 },
    /* 35 */ { 64, 64, 24, 96 },
    /* 36 */ { 64, 64, 24, 96 },
    /* 37 */ { 80, 80, 24, 96 },
    /* 38 */ { 64, 64, 24, 96 },
    /* 39 */ { 72, 72, 24, 96 },
    /* 40 */ { 72, 72, 24, 96 },
    /* 41 */ { 64, 64, 24, 96 },
    /* 42 */ { 64, 64, 24, 96 },
    /* 43 */ { 64, 64, 24, 96 },
    /* 44 */ { 64, 64, 24, 96 },
    /* 45 */ { 48, 192, 24, 96 },
    /* 46 */ { 64, 64, 24, 96 },
    /* 47 */ { 64, 64, 24, 96 },
    /* 48 */ { 64, 64, 24, 96 },
    /* 49 */ { 64, 64, 24, 96 },
    /* 50 */ { 64, 64, 24, 96 },
    /* 51 */ { 64, 184, 24, 96 },
    /* 52 */ { 64, 184, 24, 96 },
    /* 53 */ { 64, 64, 24, 96 },
    /* 54 */ { 64, 184, 24, 96 },
    /* 55 */ { 64, 64, 24, 96 },
    /* 56 */ { 64, 192, 24, 96 },
    /* 57 */ { 64, 192, 24, 96 },
    /* 58 */ { 64, 64, 24, 96 },
    /* 59 */ { 64, 64, 24, 96 },
    /* 60 */ { 64, 64, 24, 96 },
    /* 61 */ { 64, 64, 24, 96 },
    /* 62 */ { 64, 64, 24, 96 },
    /* 63 */ { 64, 64, 24, 96 },
    /* 64 */ { 64, 64, 24, 96 },
    /* 65 */ { 64, 64, 24, 96 },
    /* 66 */ { 64, 64, 24, 96 },
    /* 67 */ { 64, 64, 24, 96 },
    /* 68 */ { 64, 64, 24, 96 },
    /* 69 */ { 64, 64, 24, 96 },
    /* 70 */ { 64, 64, 24, 96 },
    /* 71 */ { 64, 64, 24, 96 },
    /* 72 */ { 64, 64, 24, 96 },
    /* 73 */ { 64, 64, 24, 96 },
};

/* 0x800E9AC8 */
void IdleUntilPlayerMovesAway(Actor *self)
{
    TownspersonWandererData *data = TOWNSPERSON_WANDERER_DATA(self);
    if (self->phase == 0) {
        data->behavior = 0;
        self->animation = 0;
        ENTITY_START_PHASE(self, 1);
    }
    if (GetDistanceXZ(&g_cachedPlayerPosition, &self->position.coordinates) > 512) {
        self->step = 1;
        ENTITY_RESET_PHASE(self);
    }
}

extern ActorFunc g_townspersonNinoHangarSteps[];

/* 0x800E86C0 */
void Townsperson_NinoHangar_RunStep(Actor *self)
{
    int dialogueMode;
    TownspersonData *data = TOWNSPERSON_DATA(self);
    int result;
    if (((data->behavior & TOWNSPERSON_IGNORES_BUMPS) == 0) && (self->touchedEntity != 0)) {
        /* Some stages turn off bump reactions with a helper that always returns zero. */
        result = AudioSequenceReturnZero(self);
        if (result != 0) {
            data->partner = self->touchedEntity;
            self->step = 4;
            ENTITY_RESET_PHASE(self);
        }
    }
    if ((data->behavior & TOWNSPERSON_IGNORES_EXAMINE) == 0) {
        result = IsPlayerExaminingEntity(self);
        if ((result != 0) && (g_dialogueEvent.active == 0)) {
            if (self->spawn.settings.spawnSetting2 & 0x40)
                dialogueMode = 0x10;
            else
                dialogueMode = 0;
            BeginDialogueWithEntity((EntityBody *)self, dialogueMode, 0, (uint16_t)self->spawn.settings.spawnSetting4);
            self->step = 2;
            ENTITY_RESET_PHASE(self);
        }
    }
    g_townspersonNinoHangarSteps[self->step](self);
    Townsperson_NinoHangar_LookByMode(self);
    if (data->lookHoldTimer != 0) {
        data->lookHoldTimer--;
        data->headTiltData.tilt.goalTurn = 0;
        data->headTiltData.tilt.goalTilt = 0;
    }
    Townsperson_StepHeadTurnTowardGoal(self, data);
    Townsperson_StepHeadTiltTowardGoal(self, data);
}
