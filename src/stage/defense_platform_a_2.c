#include "effects_small.h"
#include "entity.h"
#include "fixed_point.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "minimap_runtime_state.h"
#include "random.h"
#include "scalar_types.h"
#include "scene_data.h"
#include "shop_menu.h"
#include "weapon_functions.h"
#include "world_functions.h"
#include "zimmerman_glyde_gun.h"
#include "flag_names.h"

/* 0x800F8FBC */
void DefensePlatformASpawner_Variant1_KeepThreeDrache(SmallEntity *self)
{
    DefensePlatformASpawner_SpawnGlydeDracheNearPlayer(self, 3);
    if (IsGameFlagSet(0x680)) {
        self->step = 1;
        ENTITY_RESET_PHASE(self);
    }
}

/* 0x800F9710 */
void DefensePlatformASpawner_Variant3(SmallEntity *self)
{
    SmallEntity *smallEntity;
    SmallSpawnerData *spawnerData = SMALL_SPAWNER_DATA(self);
    switch (self->step) {
        case 0:
            spawnerData->extra.timer = 1050;
            self->step = 1;
        case 1:
            if (--spawnerData->extra.timer == 0) {
                SetGameFlag(0x680);
                self->step = 2;
                return;
            }
            break;
        case 2:
            if (IsGameFlagSet(0x681)) {
                spawnerData->extra.timer = 2700;
                self->step = 3;
                return;
            }
            break;
        case 3:
            if (spawnerData->extra.timer == 450 && (smallEntity = CreateSmallEntity()) != 0) {
                /* Small entity type 0x1b is the message trigger. */
                smallEntity->flags = ENTITY_ACTIVE;
                smallEntity->type = 0x1b;
                smallEntity->variant = 0;
                smallEntity->spawn.values.spawnValue = 0x11;
                smallEntity->spawn.settings.spawnSetting3 = 0x7f;
                smallEntity->extra.gameFlag = -1;
            }
            if (--spawnerData->extra.timer == 0) {
                smallEntity = CreateSmallEntity();
                if (smallEntity != 0) {
                    smallEntity->flags = ENTITY_ACTIVE;
                    smallEntity->type = 0x1b;
                    smallEntity->variant = 0;
                    smallEntity->spawn.values.spawnValue = 0x13;
                    smallEntity->spawn.settings.spawnSetting3 = 0x7f;
                    smallEntity->extra.gameFlag = -1;
                }
                spawnerData->extra.timer = 90;
                self->step = 4;
                return;
            }
            break;
        case 4:
            if (--spawnerData->extra.timer == 0) {
                SetGameFlag(FLAG_DEFENSE_PLATFORM_A_BATTLE_WON);
                self->step = 5;
            }
    }
}

/* 0x800F941C */
void DefensePlatformASpawner_Variant1_KeepOneDrache(SmallEntity *self)
{
    DefensePlatformASpawner_SpawnGlydeDracheNearPlayer(self, 1);
}
