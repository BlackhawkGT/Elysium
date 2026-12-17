#include "angles.h"
#include "drache_ships.h"
#include "entity.h"
#include "game_functions.h"
#include "game_globals.h"
#include "machine_functions.h"
#include "model_state_views.h"
#include "player_hit_views.h"
#include "player_views.h"
#include "scalar_types.h"
#include "scene_data.h"
#include "stage_data.h"
#include "struct_copies.h"
#include "weapon_functions.h"
#include "main_resource_bits.h"

/* 0x800F6040 */
uint8_t *GlydeDrache_SpawnBirdbot(Model *self, int variant, int angle, uint32_t stageFlag)
{
    ResidualVector offset;
    Actor *birdbot;
    offset = MakeHeadingVectorXZ((int16_t)(self->rotation.heading + ANGLE_180), 144);
    offset.y = 128;
    birdbot = CreateActor();
    if (birdbot != 0) {
        birdbot->flags = 1;
        birdbot->type = 0x2d;
        birdbot->subtype = 1;
        birdbot->variant = variant;
        birdbot->spawnFlags |= 2;
        birdbot->spawn.settings.spawnSetting = 0;
        birdbot->spawn.settings.spawnSetting4 = (uint8_t)stageFlag;
        birdbot->position.components.x.parts.units = self->position.components.x.parts.units + (uint16_t)offset.x;
        birdbot->position.components.y.parts.units = self->position.components.y.parts.units + (uint16_t)offset.y;
        birdbot->position.components.z.parts.units = self->position.components.z.parts.units + (uint16_t)offset.z;
        birdbot->rotation.heading = angle;
        ClearStageFlag(stageFlag);
        TrackCountingSpawn(birdbot, stageFlag);
    }
    return (uint8_t *)birdbot;
}
