#include "game_functions.h"
#include "angles.h"
#include "audio_state.h"
#include "effects_small.h"
#include "entity.h"
#include "entity_views.h"
#include "event_scene.h"
#include "fixed_point.h"
#include "game_globals.h"
#include "game_macros.h"
#include "geetz_wingtip_trail_work.h"
#include "models_props.h"
#include "player.h"
#include "player_views.h"
#include "scalar_types.h"
#include "world_functions.h"

/* 0x800F03D0 */
void RuinsItemInHand_Init(Model *self)
{
    int variant;
    EntityRotation playerAngles;
    LongVector rotationOutput;
    Player *player = &g_player;
    uint16_t *hitX = &RUINS_KEY_DATA(self)->activity.collision.x;
    if (AttachEntityModelDefault(self) == 0) {
        RemoveModel(self);
    } else {
        self->flags |= ENTITY_VISIBLE;
        *hitX = 0;
        variant = self->variant;
        *(uint32_t *)&self->velocity = 0;
        *(uint32_t *)&self->velocity.z = 0;
        if (variant == 0) {
            playerAngles.pitch = player->rotation.pitch;
            playerAngles.heading = player->rotation.heading;
            playerAngles.roll = player->rotation.roll;
            rotationOutput = RotateVectorYXZ(&playerAngles, -512, -64, -256);
            self->position.components.x.value = ((uint32_t)player->partPositions[7].x << 16) + rotationOutput.x;
            self->position.components.y.value = ((uint32_t)player->partPositions[7].y << 16) + rotationOutput.y;
            self->position.components.z.value = ((uint32_t)player->partPositions[7].z << 16) + rotationOutput.z;
            self->rotation.heading = player->rotation.heading + ANGLE_180;
            if (*(signed char *)&self->spawn.settings.spawnSetting == 0) {
                self->rotation.roll = ANGLE_315;
            } else {
                self->rotation.roll = 3328;
            }
        }
        self->state = 1;
        self->step = 0;
    }
}
