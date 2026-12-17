#include "stage3a_battle_scene.h"
#include "area_transition.h"
#include "entity.h"
#include "event_scene.h"
#include "flag_names.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "main_disc.h"
#include "scene_event_effects.h"
#include "scene_functions.h"
#include "event_scene_views.h"
#include "world_units.h"

/* 0x800F33E8 */
void Stage3AEvent_MoveActorAndGoToArea2(EventScene *scene)
{
    AreaTransition *transition;
    Actor *actor;
    int spotIndex;
    PositionSpot spot;
    spotIndex = 0;
    actor = scene->entitiesData.actors[8];
    switch (scene->cueTime) {
        case 0:
            scene->actorTimeData.data.stage3A.layerY = 0;
            scene->actorTimeData.data.stage3A.layerX = 0;
            scene->actorTimeData.data.stage3A.layerStepY = 0;
            scene->actorTimeData.data.stage3A.layerStepX = 0;
            scene->actorTimeData.data.stage3A.layerShown = 1;
            break;
        case 64:
            scene->actorTimeData.data.stage3A.layerShown = 0;
            FIObjectPlaced(actor); /* frame interpolation */
            actor->position.components.x.value = WORLD_UNITS(384);
            actor->position.components.y.value = WORLD_UNITS(-256);
            actor->position.components.z.value = WORLD_UNITS(6144);
            actor->velocity.z = -1024;
            spot = g_stage3AEventPart1Cue5SpotOffsets[0];
            spot.x += actor->position.components.x.parts.units;
            spot.y += actor->position.components.y.parts.units;
            spot.z += actor->position.components.z.parts.units;
            SpawnCutsceneBattleEffectAt(&spot.x, 2);
            break;
        case 72:
            spotIndex = 1;
            break;
        case 80:
            spotIndex = 2;
            break;
        case 88:
            spotIndex = 3;
            break;
        case 96:
            transition = &g_areaTransition;
            transition->state = -1;
            transition->placement = 0;
            transition->doorId = 0;
            transition->doorParam = 0;
            transition->stage = 0x3a;
            transition->area = 2;
            transition->posX = 0;
            transition->posY = 0;
            transition->posZ = 0;
            transition->angle = 0;
            transition->fadeOut = 0xff;
            transition->fadeIn = 0xff;
            EVENT_RESET_CUE_PHASES(scene);
            AdvanceEventSceneCue(1);
            break;
    }
    if (spotIndex != 0) {
        spot = g_stage3AEventPart1Cue5SpotOffsets[spotIndex];
        spot.x += actor->position.components.x.parts.units;
        spot.y += actor->position.components.y.parts.units;
        spot.z += actor->position.components.z.parts.units;
        SpawnCutsceneBattleEffectAt(&spot.x, 2);
    }
}

/* 0x800F67D8 */
/* The fourth halfword carries effect flags. */
PositionSpot g_stage3AEventPart1Cue5SpotOffsets[4] = {
    /* 0 */ { -128, -64, 0, 2 },
    /* 1 */ { -160, -64, -1024, 129 },
    /* 2 */ { 64, -192, -1024, 130 },
    /* 3 */ { -144, 40, -1024, 138 },
};
