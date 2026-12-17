#include "callbacks_entity.h"
#include "entity.h"
#include "fixed_point.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "geetz_wingtip_trail_work.h"
#include "player.h"
#include "scalar_types.h"
#include "scene_entity_functions.h"
#include "sera_after_forbidden_island.h"
#include "state_tables.h"
#include "entity_allocators.h"
#include "entity_model_parts.h"

/* 0x800EC7B4 */
void Sera_AfterForbiddenIsland_SpawnCutsceneLightAtPart(Actor *self, HeadingVector *unusedPoint)
{
    Unit *effect;
    PartPosition *modelPartPosition;
    effect = CreateStageUnit();
    if (effect != 0) {
        effect->flags = ENTITY_ACTIVE;
        effect->type = 0x19;
        effect->subtype = 3;
        effect->variant = 0;
        effect->spawnFlags |= SPAWN_LATE_UPDATE;
        modelPartPosition = GetModelPartPosition(self, 10);
        *(PartPosition **)&effect->spawn.spawnerPartPosition = modelPartPosition;
        effect->position.x = 0;
        effect->position.y = 0;
        effect->position.z = 0;
        g_seraAfterForbiddenIslandMotionTrack->light = effect;
    }
}
