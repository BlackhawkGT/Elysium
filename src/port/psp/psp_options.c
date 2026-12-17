#include <string.h>

#include "controller.h"
#include "event_scene.h"
#include "frame_counter.h"
#include "game_macros.h"
#include "message_data.h"
#include "message_flags.h"
#include "player_struct.h"
#include "scene_event_runners.h"
#include "weapon.h"

#include "psp/psp_options.h"

int g_underwaterAt30 = 0;

/* The PSP version keeps 30 FPS in the same 4 places. Its cutscenes are timed for 20 FPS. */
int UnderwaterFrameTicks(void)
{
    return g_underwaterAt30 && !(g_eventScene.flags & EVENT_RUNNING) ? 2 : 3;
}

/* Underwater a box types every third frame at 30 FPS, to keep the 20 FPS pace of its letters, pauses and voice.
   Not once confirm is pressed or the box finishes its text. */
int MessageTypingRests(const MessageWindow *box)
{
    return g_underwaterAt30 && g_player.underwater && g_ticksPerFrame == 2 && g_frameCounter % 3 == 0 &&
           !(box->flags & (MSGWIN_INSTANT | MSGWIN_FAST_FORWARD)) && !(g_controller0.pressed & CONFIRM_BUTTON);
}

/* The price of each stat's next level (attack, energy, range, rapid, special) from levels 0, 1 and 2, from the PSP's
   PSP_GAME/SYSDIR/BOOT.BIN at 0x3AE5FC (its price lookup at 0x23BFC8 is the PS1's) */
static const WeaponUpgradeCosts kPspUpgradeCosts[WEAPON_DRILL_ARM + 1][3] = {
    [WEAPON_CRUSHER] = {
        { { 100000, 75000, 0, 0, 100000 } },
        { { 400000, 95000, 0, 0, 300000 } },
        { { 700000, 115000, 0, 0, 500000 } },
    },
    [WEAPON_BUSTER_CANNON] = {
        { { 15000, 15000, 15000, 0, 0 } },
        { { 40000, 50000, 40000, 0, 0 } },
        { { 250000, 100000, 60000, 0, 0 } },
    },
    [WEAPON_HYPER_SHELL] = {
        { { 50000, 20000, 15000, 0, 10000 } },
        { { 100000, 50000, 60000, 0, 50000 } },
        { { 200000, 140000, 120000, 0, 100000 } },
    },
    [WEAPON_HOMING_MISSILE] = {
        { { 10000, 15000, 5000, 10000, 10000 } },
        { { 100000, 30000, 30000, 30000, 30000 } },
        { { 200000, 100000, 80000, 100000, 200000 } },
    },
    [WEAPON_GROUND_CRAWLER] = {
        { { 2000, 3000, 1000, 1500, 5000 } },
        { { 5000, 6000, 2500, 3500, 8500 } },
        { { 8000, 9000, 4000, 5500, 20000 } },
    },
    [WEAPON_VACUUM_ARM] = {
        { { 0, 1000, 1000, 0, 1000 } },
        { { 0, 5000, 2000, 0, 4000 } },
        { { 0, 10000, 4000, 0, 10000 } },
    },
    [WEAPON_REFLECTOR_ARM] = {
        { { 5000, 4000, 2000, 3000, 0 } },
        { { 7000, 5500, 3000, 4500, 0 } },
        { { 35000, 7000, 5000, 6000, 0 } },
    },
    [WEAPON_SHIELD_ARM] = {
        { { 7500, 12000, 8000, 30000, 0 } },
        { { 9000, 15000, 10000, 50000, 0 } },
        { { 12000, 18000, 11500, 150000, 0 } },
    },
    [WEAPON_BLADE_ARM] = {
        { { 60000, 10000, 50000, 0, 0 } },
        { { 150000, 30000, 100000, 0, 0 } },
        { { 250000, 100000, 250000, 0, 0 } },
    },
    [WEAPON_SHINING_LASER] = {
        { { 50000, 100000, 50000, 0, 0 } },
        { { 300000, 200000, 100000, 0, 0 } },
        { { 700000, 2500000, 200000, 0, 0 } },
    },
    [WEAPON_MACHINE_GUN_ARM] = {
        { { 3000, 5000, 1000, 2000, 0 } },
        { { 30000, 15000, 5000, 20000, 0 } },
        { { 50000, 25000, 10000, 50000, 0 } },
    },
    [WEAPON_SPREAD_BUSTER] = {
        { { 10000, 10000, 6500, 5000, 50000 } },
        { { 20000, 15000, 8000, 7500, 0 } },
        { { 30000, 18000, 10000, 9000, 0 } },
    },
    /* WEAPON_AQUA_BLASTER has no upgrades */
    [WEAPON_HUNTER_SEEKER] = {
        { { 10000, 10000, 0, 0, 10000 } },
        { { 15000, 20000, 0, 0, 100000 } },
        { { 25000, 30000, 0, 0, 300000 } },
    },
    [WEAPON_DRILL_ARM] = {
        { { 1000, 1000, 1000, 0, 0 } },
        { { 2000, 1500, 2000, 0, 0 } },
        { { 3000, 2000, 3000, 0, 0 } },
    },
};

/* The weapon development pages' prices, one table in the PS1 code */
extern WeaponUpgradeCosts *g_weaponUpgradeCosts[];

static WeaponUpgradeCosts s_originalCostsA[WEAPON_DRILL_ARM + 1][3];
static int s_originalCostsKept;

void UsePspUpgradePrices(void)
{
    int weapon;
    for (weapon = WEAPON_CRUSHER; weapon <= WEAPON_DRILL_ARM; weapon++) {
        if (!s_originalCostsKept) {
            memcpy(s_originalCostsA[weapon], g_weaponUpgradeCosts[weapon], sizeof s_originalCostsA[weapon]);
        }
        memcpy(g_weaponUpgradeCosts[weapon], kPspUpgradeCosts[weapon], sizeof kPspUpgradeCosts[weapon]);
    }
    s_originalCostsKept = 1;
}

void UseOriginalUpgradePrices(void)
{
    int weapon;
    for (weapon = WEAPON_CRUSHER; weapon <= WEAPON_DRILL_ARM && s_originalCostsKept; weapon++) {
        memcpy(g_weaponUpgradeCosts[weapon], s_originalCostsA[weapon], sizeof s_originalCostsA[weapon]);
    }
}
