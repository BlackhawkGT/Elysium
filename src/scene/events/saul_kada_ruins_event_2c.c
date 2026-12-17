#include "saul_kada_ruins_event_2c_scene.h"
#include "flag_names.h"
#include "game_functions.h"
#include "game_globals.h"
#include "scene_functions.h"
#include "player_struct.h"
#include "event_scene_views.h"
#include "player.h"
#include "world_units.h"
#include "game_bin_functions.h"

/* 0x800FC104 */
void SaulKadaRuinsEvent2C_StartAndPlacePlayer(EventScene *scene)
{
    Player *player = &g_player;
    ControlEntityPools(POOLS_ALL_BUT_PLAYER, POOLS_REMOVE);
    BeginEventSceneTimeline(g_saulKadaRuinsEvent2CCameraScript, g_saulKadaRuinsEvent2CTimeline);
    ResetSceneViewState();
    FIObjectPlaced(&g_player); /* frame interpolation */
    player->position.components.x.value = WORLD_UNITS(512);
    player->position.components.y.value = WORLD_UNITS(-1024);
    player->position.components.z.value = WORLD_UNITS(-5120);
    player->rotation.heading = 0;
    EVENT_START_STEP(scene, 1);
    AdvanceEventSceneTimeline();
}

/* 0x800FC1F0 */
void SaulKadaRuinsEvent2C_RespawnEntitiesAndFinish(EventScene *scene)
{
    switch (scene->phase) {
        case 0:
            scene->phase++;
        case 1:
            scene->phase++;
            break;
        case 2:
            ControlEntityPools(POOLS_ALL_BUT_PLAYER, POOLS_REMOVE);
            SpawnStageEntities(g_saulKadaRuinsEvent2CStageEntities, 3);
            RestoreSceneControlLock();
            FinishEventScene();
            break;
    }
}

/* 0x8010125C */
EventStep g_saulKadaRuinsEvent2CTimeline[2] = {
    EVENT_STEP(0, 0, 80, DoNothing),
    EVENT_END,
};

/* clang-format off */
/* 0x801011C8 */
EntitySpawn g_saulKadaRuinsEvent2CStageEntities[3] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x53, 0,  0, 0, { 0, 0, 0, 0 }, 768, -64, -6016, 2048 }, /* Sharukurusu */
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 1, SPAWN_ACTOR, 0x02, 0x53, 0, 16, 0, { 0, 0, 0, 0 }, 256, -64, -6016, 2048 }, /* Sharukurusu */
    { ENTITY_ACTIVE                 , 2, SPAWN_SMALL, 0x00, 0x16, 0,  0, 0, { 0, 0, 0, 0 },   0,   0,     0,    0 },
};
/* clang-format on */
