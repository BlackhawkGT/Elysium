/* What a read through an empty pointer finds in the PS1's first bytes of memory, and the 3D precision corners */

#include <stdint.h>

#include "audio_listener_formats.h"
#include "collision_shape.h"
#include "entity.h"
#include "entity_stats.h"
#include "event_timeline.h"
#include "game_globals.h"
#include "weapon.h"

static union {
    uint8_t bytes[16];
    EntityStats entity;
    WeaponStats weapon;
} g_emptyStatsRow = {{3, 0, 0, 0, 0x80, 0x0C, 0x5A, 0x27, 0x08, 0, 0x40, 0x03}};

EntityStats *EntityStatsOf(int type)
{
    return g_entityStats[type] != 0 ? g_entityStats[type] : &g_emptyStatsRow.entity;
}

EntityStats *VariantStatsOf(int type)
{
    return g_entityVariantStats[type] != 0 ? g_entityVariantStats[type] : &g_emptyStatsRow.entity;
}

WeaponStats *WeaponStatsOf(int weapon)
{
    return g_weaponStats[weapon] != 0 ? g_weaponStats[weapon] : &g_emptyStatsRow.weapon;
}

EntityStats *EmptyStatsRow(void)
{
    return &g_emptyStatsRow.entity;
}

static EventStep g_emptyTimeline[2] = {{3, 0, 0, 0}, {8, 0, 832, 0}};

EventStep *EmptyTimeline(void)
{
    return g_emptyTimeline;
}

EntityBody g_emptyEntity = {.flags = 3, .type = 0x80, .subtype = 0x0C, .variant = 0x5A, .statsRow = 0x27, .state = 8,
                            .phase = 0x40, .subPhase = 3};
CollisionCylinder g_emptyCollisionCylinder = {3, 0, 0x0C80, 0x275A, 8, 0x0340};
AudioListenerPosition g_emptyAudioListener = {.words = {3, 0x275A0C80, 0x03400008}};
const ShortVector g_unplacedSoundPosition = {0, 0x275A, 0x0340};
uint8_t g_missingNorthDoorSetting;

int g_chipCorners;

void UseGteCorner(float *x, float *y, uint32_t screen)
{
    if (g_chipCorners) {
        *x = (float)(int16_t)screen;
        *y = (float)(int16_t)(screen >> 16);
    }
}
