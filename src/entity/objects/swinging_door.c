#include "common_model_functions.h"
#include "entity.h"
#include "game_functions.h"
#include "angles.h"
#include "flag_names.h"
#include "game_globals.h"
#include "game_macros.h"
#include "models_misc.h"
#include "player_struct.h"
#include "struct_copies.h"
#include "callbacks_entity.h"
#include "fixed_point.h"
#include "random.h"
#include "scalar_types.h"
#include "spread_buster_spark.h"
#include "stage_sparks.h"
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

/* 0x8010A910 */
void SpreadBusterSpark_Init(Model *self, SparkSet *sparks)
{
    int i;
    uint32_t random;
    self->engineFlags |= ENGINE_KEEP_ON_AREA_CHANGE;
    for (i = 0; i < 8; i++) {
        random = NEXT_RANDOM2();
        sparks->b[i] = (random & 7) + 4;
        random = NEXT_RANDOM2();
        sparks->a[i] = random;
    }
    for (i = 0; i < 4; i++) {
        random = NEXT_RANDOM2();
        sparks->d[i] = (random & 7) + i * 4;
        random = NEXT_RANDOM2();
        sparks->c[i] = random;
    }
    sparks->count = 8;
    DrawSpreadBusterSpark(self, (unsigned int *)sparks);
    self->state++;
}
