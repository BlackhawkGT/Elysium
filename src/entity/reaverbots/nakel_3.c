#include "angles.h"
#include "effects_small.h"
#include "entity.h"
#include "fixed_point.h"
#include "frame_counter.h"
#include "flag_names.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "menu_data.h"
#include "minimap_runtime_state.h"
#include "nakel.h"
#include "nakel_shot.h"
#include "player_position_words.h"
#include "random.h"
#include "reaverbot_functions.h"
#include "scalar_types.h"
#include "struct_copies.h"
#include "weapon_shot_states.h"
#include "wrapped_weapon_updates.h"
#include "zimmerman_variant1_steps.h"

/* 0x800EA470 */
void Nakel_SinkToBottom(Actor *self)
{
    NakelData *data;
    ResidualVector target;
    PaddedShortVector position;
    int angle;
    data = (NakelData *)&self->data;
    if (!(data->status & NAKEL_HEADING_HOME)) {
        target = MakeHeadingVectorXZ((int16_t)(data->homeHeading + ANGLE_180), 1200);
        target.x = self->spawn.values.spawnValue + target.x;
        target.z = self->spawn.values.spawnValue2 + target.z;
        target.y = self->position.components.y.parts.units;
    } else {
        target = MakeHeadingVectorXZ(data->homeHeading, 1200);
        target.x = data->homeX + target.x;
        target.z = data->homeZ + target.z;
        target.y = self->position.components.y.parts.units;
    }
    MoveEntityLocal((struct EntityBody *)self, 0, 304, -384);
    position.x = self->position.components.x.parts.units;
    position.y = self->position.components.y.parts.units;
    position.z = self->position.components.z.parts.units;
    if (GetDistanceXZShort(&position.x, &target.x) >= 300) {
        angle = GetHeadingToShort(&target.x, &position.x);
        TurnEntityToward((struct EntityBody *)self, angle, 32);
    }
    data->countdown--;
    if (data->groundY + 208 > self->position.components.y.parts.units) {
        if (g_frameCounter & 7) {
            SpawnFlameTrail((EntityBody *)self, 0, &target.x);
        }
    } else if (data->groundY + 320 <= self->position.components.y.parts.units) {
        self->step = 8;
    }
}

/* 0x800E95B4 */
void Nakel_RiseToSurface(Actor *self)
{
    NakelData *data;
    uint8_t flags;
    int playerHeading;
    data = (NakelData *)&self->data;
    if ((signed char)self->animationStatus >= 0) {
        MoveEntityLocal((struct EntityBody *)self, 0,
                        g_nakelRiseToSurfaceFrameMoveY[(signed char)self->animationPose] << 4,
                        g_nakelRiseToSurfaceFrameMoveZ[(signed char)self->animationPose] << 4);
    } else {
        self->step = 2;
        data->status |= NAKEL_SPINNING;
        flags = data->status;
        if ((flags & NAKEL_STUNNED) != 0) {
            data->countdown = 18;
            NEXT_RANDOM2();
            if ((g_randomSeed & 1) != 0) {
                self->animation = 6;
                self->phase = 0;
                MoveEntityLocal((struct EntityBody *)self, 0, 0, -3200);
            } else {
                self->animation = 9;
                self->phase = 1;
                MoveEntityLocal((struct EntityBody *)self, 0, 0, -3200);
            }
        } else {
            data->countdown = 12;
            self->animation = 1;
            data->timer = 3;
            self->phase = 0;
            MoveEntityLocal((struct EntityBody *)self, 0, 0, -3200);
        }
    }
    playerHeading = GetHeadingTo(&g_player.position.coordinates, &self->position.coordinates);
    TurnEntityToward((struct EntityBody *)self, playerHeading, 64);
}

/* 0x800FAF50, 0x800FAF78, 0x8010071C */
uint16_t g_nakelRiseToSurfaceFrameMoveY[26] = {
    0xFF67, 0xFF89, 0xFFAA, 0xFFCD, 0xFFEE, 0xFFFD, 0xFFFC, 24,     25,     24,     25, 24, 25,
    11,     11,     0xFFEC, 0xFFEF, 0xFFF1, 0xFFF3, 0xFFF7, 0xFFFA, 0xFFFC, 0xFFFF, 0,  0,  0,
};

/* 0x800FAF84, 0x800FAFAC, 0x80100750 */
uint16_t g_nakelRiseToSurfaceFrameMoveZ[26] = {
    0xFFA0, 0xFFB5, 0xFFCA, 0xFFE0, 0xFFF5, 0xFFFA, 0xFFFA, 0xFFF1, 0xFFF1, 0xFFF1, 0xFFF1, 0xFFF1, 0xFFF1,
    0xFFFA, 0xFFFA, 106,    87,     67,     48,     29,     10,     0xFFFC, 0xFFFB, 0,      0,      0,
};
