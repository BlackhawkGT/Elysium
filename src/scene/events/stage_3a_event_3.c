#include "area_transition.h"
#include "angles.h"
#include "camera.h"
#include "controller.h"
#include "draw_env.h"
#include "effect_sprite.h"
#include "entity.h"
#include "entity_spawn.h"
#include "event_scene.h"
#include "event_scene_views.h"
#include "fixed_point.h"
#include "flag_names.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "gameplay_state.h"
#include "item_ids.h"
#include "items.h"
#include "linked_entity_watcher.h"
#include "main_disc.h"
#include "menu_functions.h"
#include "message_functions.h"
#include "packet_tags.h"
#include "player.h"
#include "player_functions.h"
#include "player_struct.h"
#include "player_views.h"
#include "render_functions.h"
#include "scalar_types.h"
#include "scene_data.h"
#include "scene_functions.h"
#include "stage_data.h"
#include "stage_event_state.h"
#include "stage_functions.h"
#include "state_tables.h"
#include "struct_copies.h"
#include "townsperson.h"
#include "units.h"
#include "weapon_development_weapon_list.h"
#include "world_functions.h"
#include "world_units.h"

/* 0x800F35FC */
void Stage3AEvent_SpawnGeetzAndGoToArea0(EventScene *scene)
{
    AreaTransition *transition;
    EntityBody *actor;
    int spotIndex;
    PaddedShortVector spot;
    switch (scene->cuePhase) {
        case 0:
            switch (scene->cueTime) {
                case 0:
                    ControlEntityPools(POOLS_SPAWNED_UNITS | POOLS_GROUP1_UNITS | POOLS_AREA_UNITS, POOLS_REMOVE);
                    break;
                case 20:
                    SpawnEventEntity(g_stage3AEventGeetz);
                    actor = scene->entitiesData.bodies[8];
                    spot = g_stage3AEventSpotOffsets[0];
                    spot.x += actor != 0 ? actor->position.components.x.parts.units : 0;
                    spot.y += actor != 0 ? actor->position.components.y.parts.units : 0;
                    spot.z += actor != 0 ? actor->position.components.z.parts.units : 0;
                    SpawnCutsceneBattleEffectAt(&spot.x, 3);
                    scene->cuePhase++;
                    break;
            }
            break;
        case 1:
            spotIndex = 0;
            actor = scene->entitiesData.bodies[12];
            switch (scene->cueTime) {
                case 22:
                    spotIndex = 1;
                    break;
                case 26:
                    spotIndex = 2;
                    break;
                case 33:
                    spotIndex = 3;
                    break;
                case 35:
                    RemoveEventEntity(g_stage3AEventGeetz);
                    ControlEntityPools(POOLS_SPAWNED_UNITS | POOLS_GROUP1_UNITS | POOLS_AREA_UNITS, POOLS_REMOVE);
                    scene->actorTimeData.data.stage3A.layerY = 0;
                    scene->actorTimeData.data.stage3A.layerX = 0;
                    scene->actorTimeData.data.stage3A.layerStepY = 0;
                    scene->actorTimeData.data.stage3A.layerStepX = 0;
                    scene->actorTimeData.data.stage3A.layerShown = 1;
                    scene->cuePhase++;
                    return;
            }
            if (spotIndex != 0) {
                spot = g_stage3AEventSpotOffsets[spotIndex];
                spot.x += actor != 0 ? actor->position.components.x.parts.units : 0;
                spot.y += actor != 0 ? actor->position.components.y.parts.units : 0;
                spot.z += actor != 0 ? actor->position.components.z.parts.units : 0;
                SpawnCutsceneBattleEffectAt(&spot.x, 3);
            }
            break;
        case 2:
            switch ((scene->cueTime - 35) & 0xf) {
                case 1:
                    scene->entitiesData.headers[10]->spawn.settings.spawnSetting2 = 1;
                    break;
                case 5:
                    scene->entitiesData.headers[11]->spawn.settings.spawnSetting2 = 2;
                    break;
                case 9:
                    scene->entitiesData.headers[10]->spawn.settings.spawnSetting2 = 2;
                    break;
                case 13:
                    scene->entitiesData.headers[11]->spawn.settings.spawnSetting2 = 1;
                    break;
            }
            if (scene->cueTime == 100) {
                transition = &g_areaTransition;
                transition->state = -1;
                transition->placement = 0;
                transition->doorId = 0;
                transition->doorParam = 0;
                transition->stage = 0x3a;
                transition->area = 0;
                transition->posX = 0;
                transition->posY = 0;
                transition->posZ = 0;
                transition->angle = 0;
                transition->fadeOut = 0xff;
                transition->fadeIn = 0xff;
                EVENT_RESET_CUE_PHASES(scene);
                AdvanceEventSceneCue(1);
            }
            break;
    }
}

/* 0x800F3304 */
void Stage3AEvent_ShakeAndGoToArea0(EventScene *scene)
{
    switch (scene->cuePhase) {
        case 0:
            ControlEntityPools(POOLS_SPAWNED_UNITS | POOLS_GROUP1_UNITS | POOLS_AREA_UNITS, POOLS_REMOVE);
            StartCameraShake(CAMERA_SHAKE_IF_STRONGER, 1024, 16);
            StartVibration(0x401, 0x10450f8);
            scene->cuePhase++;
            break;
        case 1:
            if (scene->cueTime == 120) {
                AreaTransition *transition = &g_areaTransition;
                transition->state = -1;
                transition->stage = 0x3a;
                transition->placement = 0;
                transition->doorId = 0;
                transition->doorParam = 0;
                transition->area = 0;
                transition->posX = 0;
                transition->posY = 0;
                transition->posZ = 0;
                transition->angle = 0;
                transition->fadeOut = 0xff;
                transition->fadeIn = 0xff;
                EVENT_RESET_CUE_PHASES(scene);
                AdvanceEventSceneCue(1);
                return;
            }
            break;
    }
}

/* 0x800F2DD4 */
void Stage3AEvent_GoToArea0_2(EventScene *scene)
{
    AreaTransition *transition;
    if (scene->cueTime == 250) {
        g_areaTransition.state = -1;
        transition = &g_areaTransition;
        transition->placement = 0;
        transition->doorId = 0;
        transition->doorParam = 0;
        transition->stage = 0x3a;
        transition->area = 0;
        transition->posX = 0;
        transition->posY = 0;
        transition->posZ = 0;
        transition->angle = 0;
        transition->fadeOut = 0xff;
        transition->fadeIn = 0xff;
        EVENT_RESET_CUE_PHASES(scene);
        AdvanceEventSceneCue(1);
    }
}

/* 0x800F2EF0 */
void Stage3AEvent_GoToArea0_3(EventScene *scene)
{
    AreaTransition *transition;
    if (scene->cueTime == 250) {
        g_areaTransition.state = -1;
        transition = &g_areaTransition;
        transition->placement = 0;
        transition->doorId = 0;
        transition->doorParam = 0;
        transition->stage = 0x3a;
        transition->area = 0;
        transition->posX = 0;
        transition->posY = 0;
        transition->posZ = 0;
        transition->angle = 0;
        transition->fadeOut = 0xff;
        transition->fadeIn = 0xff;
        EVENT_RESET_CUE_PHASES(scene);
        AdvanceEventSceneCue(1);
    }
}

/* 0x800F2E60 */
void Stage3AEvent_GoToArea1After80(EventScene *scene)
{
    AreaTransition *transition;
    if (scene->cueTime == 80) {
        g_areaTransition.state = -1;
        transition = &g_areaTransition;
        transition->placement = 0;
        transition->doorId = 0;
        transition->doorParam = 0;
        transition->stage = 0x3a;
        transition->area = 1;
        transition->posX = 0;
        transition->posY = 0;
        transition->posZ = 0;
        transition->angle = 0;
        transition->fadeOut = 0xff;
        transition->fadeIn = 0xff;
        EVENT_RESET_CUE_PHASES(scene);
        AdvanceEventSceneCue(1);
    }
}

/* 0x800F67F8 */
/* The 4th value holds effect flags, even though this table uses the vector type. */
PaddedShortVector g_stage3AEventSpotOffsets[4] = {
    /* 0 */ { -64, -64, 32, 2 },
    /* 1 */ { -100, -128, -512, 129 },
    /* 2 */ { 96, -64, -512, 138 },
    /* 3 */ { -80, 96, -512, 136 },
};
