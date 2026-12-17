#pragma once
/* The PS1 math the game's code relies on, the first bytes of the PS1's memory, and the 3D precision setting's
   corners */
#include <stdint.h>

#include "ps1_library/library_math.h"

/* The PS1's random numbers, without which the demos don't play out as recorded. Visual C++'s stdlib.h comes
   before the macro, which would rename its rand. */
#ifndef __cplusplus
#ifdef _MSC_VER
#include <stdlib.h>
#endif
#define rand Ps1Rand
#define srand Ps1Srand
#endif

#ifdef __cplusplus
extern "C" {
#endif
/* A stats table's row for an entity type or a weapon, or for none what the PS1 reads there, its first 16 bytes
   (the BIOS's 3 in the first word, then the exception code, SCPH-1001 BIOS 0x80000EB0), so life 3 and hit
   strength 0x80 */
struct EntityStats *EntityStatsOf(int type);
struct EntityStats *VariantStatsOf(int type);
struct WeaponStats *WeaponStatsOf(int weapon);
struct EntityStats *EmptyStatsRow(void);
/* An entity, a lock-on shape, the sound listener, a sound's position and a cutscene's timeline as an empty pointer
   finds them */
extern struct EntityBody g_emptyEntity;
extern struct CollisionCylinder g_emptyCollisionCylinder;
extern union AudioListenerPosition g_emptyAudioListener;
extern const struct ShortVector g_unplacedSoundPosition;
struct EventStep *EmptyTimeline(void);
/* The spawn setting door scene 11 gives the north door Elysium's area 2 doesn't have */
extern uint8_t g_missingNorthDoorSetting;
/* With the PS1's corners, the 3D is drawn and its facing decided at the PS1's whole pixels */
extern int g_chipCorners;
void UseGteCorner(float *x, float *y, uint32_t screen);
#ifdef __cplusplus
}
#endif
