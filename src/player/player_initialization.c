#include "player_struct.h"
#include "player_initialization.h"
#include "game_functions.h"
#include "game_globals.h"
#include "gameplay_state.h"
#include "save_state_views.h"
#include "game_flag_load.h"
#include "player_weapon_loading.h"
#include "scene_audio_listener.h"
#include "item_ids.h"
#include "items.h"
#include "flag_names.h"
#include "weapon.h"

/* 0x800C34E8 */
void InitializePlayerState(int restore)
{
    int i;
    SaveData *saved = &g_saveBuffer;
    SaveGameplayState *state = &g_saveGameplayState;
    PlayerSaveData *player = (PlayerSaveData *)&g_player;
    player->record.flags = 3;
    player->record.engineFlags = 3;
    *(uint32_t *)&player->record.bodyKind = 0;
    player->record.spawnSettings = 0;
    PLAYER_START_STATE(&player->record, PLAYER_STATE_START);
    player->record.collisionShape = &g_playerDefaultCollisionShape;
    player->record.invincible = 0;
    player->record.invincibleTimer = 0;
    player->record.talking = 0;
    player->record.bodyKind = state->current.savedPlayerBodyKind;
    player->record.variant = g_playerBodyFileVariant;
    if (restore == 0) {
        player->record.status = 0;
        player->record.beingPulled = 0;
        player->record.maxSinkDepth = 0;
        player->record.slowdown = 0;
        player->record.slipping = 0;
        player->record.underwater = 0;
        player->record.drag = 0;
        player->record.statusTimers[0] = 0;
        player->record.statusTimers[1] = 0;
        player->record.statusTimers[2] = 0;
        player->record.statusTimers[3] = 0;
        player->record.helmet = 0;
        player->record.shoes = 0;
        player->record.armor = 0;
        for (i = 0; i < 36; i++) {
            player->equipment.ownedBusterParts[i] = 0;
        }
        for (i = 0; i < 20; i++) {
            player->record.weaponLevels[i][0] = 0;
            player->record.weaponLevels[i][1] = 0;
            player->record.weaponLevels[i][2] = 0;
            player->record.weaponLevels[i][3] = 0;
            player->record.weaponLevels[i][4] = 0;
        }
        switch (state->current.difficulty) {
            case 0:
                player->record.life = player->record.maxLife = 160;
                player->equipment.equippedBusterParts = 0x1f;
                SetGameFlag(ITEM_FLAG_BASE + ITEM_CLASS_C_LICENSE);
                SetGameFlag(ITEM_FLAG_BASE + ITEM_ACCESSORY_PACK_OMEGA);
                player->record.weaponLevels[WEAPON_MEGA_BUSTER][STAT_ATTACK] = 7;
                player->record.weaponLevels[WEAPON_MEGA_BUSTER][STAT_ENERGY] = 7;
                player->record.weaponLevels[WEAPON_MEGA_BUSTER][STAT_RANGE] = 7;
                player->record.weaponLevels[WEAPON_MEGA_BUSTER][STAT_RAPID] = 7;
                break;
            case 1:
                player->record.life = player->record.maxLife = 80;
                player->equipment.equippedBusterParts = 0;
                SetGameFlag(ITEM_FLAG_BASE + ITEM_CLASS_B_LICENSE);
                break;
            case 2:
                player->record.life = player->record.maxLife = 80;
                player->equipment.equippedBusterParts = 0;
                SetGameFlag(ITEM_FLAG_BASE + ITEM_CLASS_A_LICENSE);
                SetGameFlag(FLAG_ROLL_DIARY_ENTRY_BASE + 4);
                break;
            case 3:
                player->record.life = player->record.maxLife = 80;
                player->equipment.equippedBusterParts = 0;
                SetGameFlag(ITEM_FLAG_BASE + ITEM_CLASS_S_LICENSE);
                SetGameFlag(FLAG_ROLL_DIARY_ENTRY_BASE + 5);
                break;
            case 4:
                player->record.life = player->record.maxLife = 80;
                player->equipment.equippedBusterParts = 0;
                SetGameFlag(ITEM_FLAG_BASE + ITEM_CLASS_SS_LICENSE);
                break;
        }
        switch (g_saveGameplayState.current.startingLoadout) {
            case 0:
                player->record.equippedSpecialWeapon = ITEM_AQUA_BLASTER;
                player->record.selectedMainWeapon = ITEM_MEGA_BUSTER;
                player->record.specialWeaponAllowed = 1;
                SetGameFlag(ITEM_FLAG_BASE + ITEM_AQUA_BLASTER);
                break;
            case 1:
                player->record.equippedSpecialWeapon = ITEM_HOMING_MISSILE;
                player->record.selectedMainWeapon = ITEM_MEGA_BUSTER;
                player->record.specialWeaponAllowed = 0;
                SetGameFlag(ITEM_FLAG_BASE + ITEM_HOMING_MISSILE);
                break;
            case 2:
                player->record.equippedSpecialWeapon = ITEM_GROUND_CRAWLER;
                player->record.selectedMainWeapon = ITEM_MEGA_BUSTER;
                player->record.specialWeaponAllowed = 1;
                SetGameFlag(ITEM_FLAG_BASE + ITEM_GROUND_CRAWLER);
                SetGameFlag(ITEM_FLAG_BASE + ITEM_POWER_RAISER_ALPHA);
                SetGameFlag(ITEM_FLAG_BASE + ITEM_TURBO_CHARGER_ALPHA);
                player->record.weaponLevels[WEAPON_MEGA_BUSTER][STAT_ATTACK] = 4;
                player->record.weaponLevels[WEAPON_MEGA_BUSTER][STAT_ENERGY] = 4;
                player->record.weaponLevels[WEAPON_MEGA_BUSTER][STAT_RANGE] = 0;
                player->record.weaponLevels[WEAPON_MEGA_BUSTER][STAT_RAPID] = 0;
                SetGameFlag(ITEM_FLAG_BASE + ITEM_NORMAL_HELMET);
                SetGameFlag(ITEM_FLAG_BASE + ITEM_HYDROJETS);
                SetGameFlag(ITEM_FLAG_BASE + ITEM_LINK_ARMOR);
                player->record.helmet = 1;
                player->record.shoes = 2;
                player->record.armor = 4;
                break;
            case 3:
                player->record.equippedSpecialWeapon = 0;
                player->record.selectedMainWeapon = ITEM_MEGA_BUSTER;
                player->record.specialWeaponAllowed = 0;
                SetGameFlag(ITEM_FLAG_BASE + ITEM_POWER_RAISER);
                SetGameFlag(ITEM_FLAG_BASE + ITEM_BUSTER_UNIT);
                player->record.weaponLevels[WEAPON_MEGA_BUSTER][STAT_ATTACK] = 3;
                player->record.weaponLevels[WEAPON_MEGA_BUSTER][STAT_ENERGY] = 0;
                player->record.weaponLevels[WEAPON_MEGA_BUSTER][STAT_RANGE] = 2;
                player->record.weaponLevels[WEAPON_MEGA_BUSTER][STAT_RAPID] = 0;
                SetGameFlag(ITEM_FLAG_BASE + ITEM_PADDED_HELMET);
                SetGameFlag(ITEM_FLAG_BASE + ITEM_JET_SKATES);
                SetGameFlag(ITEM_FLAG_BASE + ITEM_PADDED_ARMOR);
                player->record.helmet = 2;
                player->record.shoes = 1;
                player->record.armor = 2;
                break;
            case 4:
                player->record.equippedSpecialWeapon = ITEM_HYPER_SHELL;
                player->record.selectedMainWeapon = ITEM_MEGA_BUSTER;
                player->record.specialWeaponAllowed = 1;
                SetGameFlag(ITEM_FLAG_BASE + ITEM_HYPER_SHELL);
                SetGameFlag(ITEM_FLAG_BASE + ITEM_POWER_RAISER);
                SetGameFlag(ITEM_FLAG_BASE + ITEM_BUSTER_UNIT);
                player->record.weaponLevels[WEAPON_MEGA_BUSTER][STAT_ATTACK] = 3;
                player->record.weaponLevels[WEAPON_MEGA_BUSTER][STAT_ENERGY] = 0;
                player->record.weaponLevels[WEAPON_MEGA_BUSTER][STAT_RANGE] = 2;
                player->record.weaponLevels[WEAPON_MEGA_BUSTER][STAT_RAPID] = 0;
                player->record.weaponLevels[WEAPON_HYPER_SHELL][STAT_SPECIAL] = 3;
                SetGameFlag(ITEM_FLAG_BASE + ITEM_JET_SKATES);
                SetGameFlag(ITEM_FLAG_BASE + ITEM_LINK_ARMOR);
                player->record.shoes = 1;
                player->record.armor = 4;
                break;
#if MML2_REGION_US
            case 5:
                player->record.equippedSpecialWeapon = ITEM_HOMING_MISSILE;
                player->record.selectedMainWeapon = ITEM_MEGA_BUSTER;
                player->record.specialWeaponAllowed = 1;
                SetGameFlag(ITEM_FLAG_BASE + ITEM_HOMING_MISSILE);
                SetGameFlag(ITEM_FLAG_BASE + ITEM_ACCESSORY_PACK_OMEGA);
                player->equipment.equippedBusterParts = 0x1f;
                player->record.weaponLevels[WEAPON_MEGA_BUSTER][STAT_ATTACK] = 7;
                player->record.weaponLevels[WEAPON_MEGA_BUSTER][STAT_ENERGY] = 7;
                player->record.weaponLevels[WEAPON_MEGA_BUSTER][STAT_RANGE] = 7;
                player->record.weaponLevels[WEAPON_MEGA_BUSTER][STAT_RAPID] = 7;
                SetGameFlag(ITEM_FLAG_BASE + ITEM_PADDED_HELMET);
                SetGameFlag(ITEM_FLAG_BASE + ITEM_JET_SKATES);
                SetGameFlag(ITEM_FLAG_BASE + ITEM_LINK_ARMOR_OMEGA);
                player->record.helmet = 2;
                player->record.shoes = 1;
                player->record.armor = 5;
                SetGameFlag(ITEM_FLAG_BASE + ITEM_ENERGY_CANTEEN);
                g_saveGameplayState.energyCanteenCharge = 5;
                g_saveGameplayState.energyCanteenCapacity = 5;
                break;
            case 6:
                player->record.equippedSpecialWeapon = ITEM_HYPER_SHELL;
                player->record.selectedMainWeapon = ITEM_MEGA_BUSTER;
                player->record.specialWeaponAllowed = 1;
                SetGameFlag(ITEM_FLAG_BASE + ITEM_HYPER_SHELL);
                SetGameFlag(ITEM_FLAG_BASE + ITEM_POWER_RAISER_OMEGA);
                SetGameFlag(ITEM_FLAG_BASE + ITEM_RANGE_BOOSTER_OMEGA);
                player->equipment.equippedBusterParts = 0x903;
                player->record.weaponLevels[WEAPON_MEGA_BUSTER][STAT_ATTACK] = 7;
                player->record.weaponLevels[WEAPON_MEGA_BUSTER][STAT_ENERGY] = 0;
                player->record.weaponLevels[WEAPON_MEGA_BUSTER][STAT_RANGE] = 7;
                player->record.weaponLevels[WEAPON_MEGA_BUSTER][STAT_RAPID] = 0;
                SetGameFlag(ITEM_FLAG_BASE + ITEM_PADDED_HELMET);
                SetGameFlag(ITEM_FLAG_BASE + ITEM_JET_SKATES);
                SetGameFlag(ITEM_FLAG_BASE + ITEM_KEVLAR_ARMOR);
                player->record.helmet = 2;
                player->record.shoes = 1;
                player->record.armor = 6;
                SetGameFlag(ITEM_FLAG_BASE + ITEM_ENERGY_CANTEEN);
                SetGameFlag(ITEM_FLAG_BASE + ITEM_HYPER_CARTRIDGE);
                g_saveGameplayState.energyCanteenCharge = 5;
                g_saveGameplayState.energyCanteenCapacity = 5;
                break;
            case 7:
                player->record.equippedSpecialWeapon = ITEM_MACHINE_GUN_ARM;
                player->record.selectedMainWeapon = ITEM_MEGA_BUSTER;
                player->record.specialWeaponAllowed = 1;
                SetGameFlag(ITEM_FLAG_BASE + ITEM_MACHINE_GUN_ARM);
                SetGameFlag(ITEM_FLAG_BASE + ITEM_POWER_RAISER_ALPHA);
                SetGameFlag(ITEM_FLAG_BASE + ITEM_RANGE_BOOSTER_ALPHA);
                player->equipment.equippedBusterParts = 0x802;
                player->record.weaponLevels[WEAPON_MEGA_BUSTER][STAT_ATTACK] = 4;
                player->record.weaponLevels[WEAPON_MEGA_BUSTER][STAT_ENERGY] = 0;
                player->record.weaponLevels[WEAPON_MEGA_BUSTER][STAT_RANGE] = 4;
                player->record.weaponLevels[WEAPON_MEGA_BUSTER][STAT_RAPID] = 0;
                SetGameFlag(ITEM_FLAG_BASE + ITEM_PADDED_HELMET);
                SetGameFlag(ITEM_FLAG_BASE + ITEM_JET_SKATES);
                SetGameFlag(ITEM_FLAG_BASE + ITEM_LINK_ARMOR);
                player->record.helmet = 2;
                player->record.shoes = 1;
                player->record.armor = 4;
                SetGameFlag(ITEM_FLAG_BASE + ITEM_ENERGY_CANTEEN);
                g_saveGameplayState.energyCanteenCharge = 10;
                g_saveGameplayState.energyCanteenCapacity = 10;
#endif
        }
        LoadSpecialWeaponStats(1);
    } else {
        player->spatial.position = ((SaveTransferData *)saved)->player.position;
        player->record.rotation.heading = saved->playerHeading;
        player->record.rotation.roll = 0;
        player->record.rotation.pitch = 0;
        player->record.life = saved->playerLife;
        player->record.maxLife = saved->playerMaxLife;
        player->record.status = saved->playerStateBits;
        player->record.beingPulled = saved->beingPulled;
        player->record.maxSinkDepth = saved->maxSinkDepth;
        player->record.slowdown = saved->slowdown;
        player->record.slipping = saved->slipping;
        player->record.underwater = saved->underwater;
        player->record.drag = saved->drag;
        player->record.statusTimers[0] = saved->statusTimers[0];
        player->record.statusTimers[1] = saved->statusTimers[1];
        player->record.statusTimers[2] = saved->statusTimers[2];
        player->record.statusTimers[3] = saved->statusTimers[3];
        player->record.equippedSpecialWeapon = saved->equippedSpecialWeapon;
        player->record.selectedMainWeapon = saved->selectedMainWeapon;
        player->record.specialWeaponAllowed = saved->specialWeaponAllowed;
        player->record.specialWeaponMaxReserve = saved->specialWeaponMaxReserve;
        player->record.specialWeaponReserve = saved->specialWeaponReserve;
        player->record.specialWeaponMaxEnergy = saved->specialWeaponMaxEnergy;
        player->record.specialWeaponRecharge = saved->specialWeaponRecharge;
        player->record.specialWeaponShotCost = saved->specialWeaponShotCost;
        player->record.specialWeaponEnergy = saved->specialWeaponEnergy;
        player->record.helmet = saved->equippedHelmet;
        player->record.shoes = saved->equippedShoes;
        player->record.armor = saved->equippedArmor;
        player->equipment.equippedBusterParts = saved->equippedBusterParts;
        for (i = 0; i < 36; i++) {
            player->equipment.ownedBusterParts[i] = saved->ownedBusterParts[i];
        }
        for (i = 0; i < 20; i++) {
            player->record.weaponLevels[i][0] = saved->weaponLevels[i].levels[0];
            player->record.weaponLevels[i][1] = saved->weaponLevels[i].levels[1];
            player->record.weaponLevels[i][2] = saved->weaponLevels[i].levels[2];
            player->record.weaponLevels[i][3] = saved->weaponLevels[i].levels[3];
            player->record.weaponLevels[i][4] = saved->weaponLevels[i].levels[4];
        }
    }
    SetAudioListener(&player->record.position, &player->record.rotation, 0);
}
