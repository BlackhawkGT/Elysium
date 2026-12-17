#include "player_struct.h"
#include "player_views.h"
#include "angles.h"
#include "entity.h"
#include "event_scene.h"
#include "fixed_point.h"
#include "flag_names.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "item_ids.h"
#include "items.h"
#include "minimap_runtime_state.h"
#include "player.h"
#include "scalar_types.h"
#include "scene_data.h"
#include "event_scene_views.h"
#include "townsperson.h"
#include "weapon_functions.h"
#include "world_functions.h"
#include "scene_script.h"
#include "game_player_animation.h"
#include "main_tables.h"

/* 0x800FEA4C */
void CalbaniaEvent26_StartByCardKey(EventScene *scene)
{
    Player *player = &g_player;
    int flags;
    int unused;
    int result;
    uint32_t unused2;
    switch (scene->phase) {
        case 0:
            scene->phase = 1;
            scene->flags |= EVENT_SKIP_LOCKED;
            ControlEntityPools(0xefe, POOLS_REMOVE);
            ResetSceneViewState();
            result = IsGameFlagSet(ITEM_FLAG_BASE + ITEM_DOOR_CARD_KEY_1);
            if (result != 0) {
                BeginEventSceneTimeline(g_calbaniaEvent26CardKeyCameraScript, g_calbaniaEvent26Timeline);
            } else {
                BeginEventSceneTimeline(g_calbaniaEvent26NoCardKeyCameraScript, g_calbaniaEvent26Timeline);
                player->flags &= ~(ENTITY_ACTIVE | ENTITY_VISIBLE);
            }
            AdvanceEventSceneTimeline();
            PLAYER_DATA(player)->scene.rotationOffset[0] = 0;
            PLAYER_DATA(player)->scene.rotationOffset[1] = 0;
            player->eyeFrame = 0;
            player->mouthFrame = 0;
            FIObjectPlaced(&g_player); /* frame interpolation */
            player->position.components.x.value = 0x3000000;
            player->position.components.y.value = 0xfe500000;
            player->position.components.z.value = 0xf2280000;
            player->rotation.heading = ANGLE_90;
        case 1:
            result = TryEnterPlayerEventState();
            if (result == 0) {
                scene->phase++;
                RequestPlayerAnimation(1, 0, PLAYER_ANIMATION_RESTART);
                return;
            }
            break;
        case 2:
            scene->phase++;
            result = IsGameFlagSet(ITEM_FLAG_BASE + ITEM_DOOR_CARD_KEY_1);
            if (result != 0) {
                PlayVoiceClip(0x10);
            } else {
                PlayVoiceClip(0x11);
            }
        case 3:
            result = IsCurrentStreamPlaying();
            if (result != 0) {
                flags = scene->flags;
                EVENT_START_STEP(scene, 1);
                scene->flags = flags & ~EVENT_SKIP_LOCKED;
            }
            result = IsGameFlagSet(ITEM_FLAG_BASE + ITEM_DOOR_CARD_KEY_1);
            if (result != 0) {
                MoveEntityLocal((EntityBody *)&g_player, 0, 0, -240);
                player->position.components.y.parts.units = GetEntityFloorHeight((EntityBody *)player);
            }
    }
}

/* 0x80108C98 */
SceneWord g_calbaniaEvent26NoCardKeyCameraScript[10] = {
    SCENE_AT_FRAME(0),
    SCENE_FOCUS_AT(225, -1514, -780),
    SCENE_CAMERA_ANGLE(1317, 4094, 1189),
    SCENE_END,
};

/* 0x80108CC0 (US 0x80109240) */
EventStep g_calbaniaEvent26Timeline[2] = {
    EVENT_STEP(0, 0, 180, CalbaniaEvent26_WalkThroughExplosions),
    EVENT_END,
};
