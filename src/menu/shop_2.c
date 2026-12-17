#include "animation_pose_build.h"
#include "callbacks_entity.h"
#include "entity.h"
#include "flutter_event_74_steps.h"
#include "fixed_point.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "message_functions.h"
#include "scalar_types.h"
#include "shop_menu.h"
#include "shop_scene_steps.h"
#include "world_functions.h"
#include "flag_names.h"
void AddShopStockForProgress();
void RefreshShopSoldOutFlags();


/* 0x800EBADC */
void OpenShopScene(EventScene *scene)
{
    ShopMenu *menu = &g_shopMenu;
    SetMessageGlobalModeFlags(2);
    BeginEventSceneTimeline(g_shopSceneSetup, g_shopSceneTimeline);
    ResetSceneViewState();
    AdvanceEventSceneTimeline();
    ZeroWordRange(menu, &menu->price);
    if (IsGameFlagSet(FLAG_SECOND_SHOP_REQUESTED) != 0) {
        menu->shopIndex = 1;
    } else {
        menu->shopIndex = 0;
    }
    AddShopStockForProgress(menu);
    RefreshShopSoldOutFlags(menu);
    EVENT_START_STEP(scene, 1);
}

/* JP 0x800F1514; US 0x800F1820 in DAT/ST0AT.BIN */
EventStep g_shopSceneTimeline[2] = {
    { 0, 0, -1, RunShopMenuState },
    { 0xff, 0, 0, 0 },
};

/* JP 0x800F1524; US 0x800F1830 in DAT/ST0AT.BIN */
/* The last of the door scenes' camera views (pitch, heading from the player, distance). */
PaddedShortVector g_unusedShopSceneCameraViews[1] = {
    { 208, 2048, 800, 0 },
};
