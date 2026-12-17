#include "cavern_stages.h"
#include "flag_names.h"
#include "message_ids.h"
#include "player.h"
#include "scalar_types.h"
#include "scene_script.h"
#include "stage_event_state.h"
#include "stage_tables.h"
#include "state_tables.h"
#include "treasure_chest_contents.h"

void UpdateCavernsArea0(StageEventState *state);
void UpdateCavernsArea1(StageEventState *state);
void UpdateCavernsArea2(StageEventState *state);
void UpdateCavernsArea3(StageEventState *state);
void UpdateCavernsArea4(StageEventState *state);
void UpdateCavernsArea5(StageEventState *state);
void UpdateCavernsArea6(StageEventState *state);
void UpdateKimotomaCavernsArea7(StageEventState *state);
void UpdateCavernsArea8(StageEventState *state);
void UpdateKimotomaCavernsArea9(StageEventState *state);
void UpdateKimotomaCavernsArea10(StageEventState *state);

/* 0x800FED64 */
StageAreaUpdate g_kimotomaCavernsAreaUpdates[] = {
    UpdateCavernsArea0, UpdateCavernsArea1,         UpdateCavernsArea2,          UpdateCavernsArea3,
    UpdateCavernsArea4, UpdateCavernsArea5,         UpdateCavernsArea6,          UpdateKimotomaCavernsArea7,
    UpdateCavernsArea8, UpdateKimotomaCavernsArea9, UpdateKimotomaCavernsArea10,
};

void UpdateGroundDebris(Unit *state);
void UpdateAttachedGlow(Unit *state);
void UpdateEnergyBallBurst(Unit *self);
void UpdateScreenWave2(Unit *self);

/* 0x800FD66C */
/* clang-format off */
UnitFunc g_kimotomaCavernsUnitTypes[16] = {
    0, UpdateGroundDebris, 0, 0, 0, 0, UpdateAttachedGlow, 0,
    UpdateEnergyBallBurst, 0, UpdateScreenWave2, 0, 0, 0, 0, 0,
};
/* clang-format on */

extern TreasureChestContents g_treasureChestContents0[];

/* 0x800FF0D0 */
extern const TreasureChestContents *g_treasureChestContents[1];

void KimotomaCaverns_UpdateCrumbleDust(SmallEntity *self);
void ResetSpawnerAndStart(SmallEntity *spawner);

/* 0x800FF6E0 */
SmallEntityFunc g_kimotomaCavernsStageSmallEntityStates[] = {
    ResetSpawnerAndStart,
    KimotomaCaverns_UpdateCrumbleDust,
};

/* 0x800FDA84 */
GroupSpawn g_kimotomaCavernsSpawnGroup4[1] = {
    { LIST_END },
};

/* clang-format off */
/* 0x800FDA9C */
GroupSpawn g_kimotomaCavernsSpawnGroup9[4] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x76, 0, 0, 1, { 2, 1, 0, 0 }, 0, -256, -1024, 0, STAGE_FLAG_KIMOTOMA_CAVERNS_AREA9_MIDOSU_1_DEFEATED },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x76, 0, 0, 1, { 2, 1, 0, 0 }, 1024, -256, 512, 0, STAGE_FLAG_KIMOTOMA_CAVERNS_AREA9_MIDOSU_2_DEFEATED },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x76, 0, 0, 1, { 2, 1, 0, 0 }, -1024, -256, 512, 0, STAGE_FLAG_KIMOTOMA_CAVERNS_AREA9_MIDOSU_3_DEFEATED },
    { LIST_END },
};
/* clang-format on */

/* 0x800FDAFC */
GroupSpawn g_kimotomaCavernsSpawnGroup10[2] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x56, 0, 1, 0, { 0, 0, 0, 0 }, 0, 0, 0, 65280, 76 },
    { LIST_END },
};

/* 0x800FDB2C */
GroupSpawn g_kimotomaCavernsSpawnGroup0[7] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x04, 0, 0, 1, { 0, 0, 0, 0 }, -1024, 0, -2048, 0, 1 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x15, 1, 3, 0, { 0, 0, 0, 0 }, 3072, 0, 1536, 0, 2 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x19, 0, 0, 1, { 0, 0, 0, 0 }, 0, 0, 3456, 3072, 3 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x19, 0, 0, 1, { 0, 0, 0, 0 }, 1024, 0, 3712, 3072, 4 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_MODEL, 0x02, 0x04, 0, 0, 0, { 0, 0, 0, 0 }, -1280, -256, -1536, 0, 5 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_MODEL, 0x02, 0x04, 0, 0, 0, { 0, 0, 0, 0 }, -768, -256, -1280, 0, 6 },
    { LIST_END },
};

/* 0x800FDBD4 */
GroupSpawn g_kimotomaCavernsSpawnGroup1[2] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x15, 1, 3, 0, { 0, 0, 0, 0 }, 0, -256, 0, 3072, 9 },
    { LIST_END },
};

/* 0x800FDC04 */
GroupSpawn g_kimotomaCavernsSpawnGroup2[5] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x19, 0, 0, 1, { 0, 0, 0, 0 }, 512, 0, -768, 2816, 17 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x77, 0, 0, 1, { 2, 0, 0, 0 }, -768, -128, -512, 3072, 18 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x77, 0, 0, 1, { 2, 0, 0, 0 }, -1536, -256, 1024, 0, 19 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x77, 0, 0, 1, { 2, 0, 0, 0 }, 1024, -128, 1024, 3072, 20 },
    { LIST_END },
};

/* 0x800FDC7C */
GroupSpawn g_kimotomaCavernsSpawnGroup3[6] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x19, 0, 0, 1, { 0, 0, 0, 0 }, 512, 0, -4096, 0, 25 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x04, 0, 0, 1, { 0, 0, 0, 0 }, -1536, 0, 0, 0, 26 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_MODEL, 0x02, 0x04, 0, 0, 0, { 0, 0, 0, 0 }, -1408, -256, 4096, 0, 27 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_MODEL, 0x02, 0x04, 0, 0, 0, { 0, 0, 0, 0 }, -1664, -256, 4608, 0, 28 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_MODEL, 0x02, 0x04, 0, 0, 0, { 0, 0, 0, 0 }, -1408, -256, 5120, 0, 29 },
    { LIST_END },
};

/* clang-format off */
/* 0x800FDD0C */
GroupSpawn g_kimotomaCavernsSpawnGroup5[8] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x19, 0, 0, 1, { 0, 0, 0, 0 }, -1280, 0, -1792, 2048, 41 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x19, 0, 0, 1, { 0, 0, 0, 0 }, -1792, 0, -256, 0, 42 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x04, 0, 0, 1, { 0, 0, 0, 0 }, 0, 0, -1024, 1024, 43 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x04, 0, 0, 1, { 0, 0, 0, 0 }, 3584, 0, 1024, 1024, 44 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x15, 1, 4, 0, { 0, 0, 0, 0 }, 2560, 0, -3072, 2048, 45 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_MODEL, 0x02, 0x04, 0, 0, 0, { 0, 0, 0, 0 }, 1280, -256, -1152, 1024, 46 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_MODEL, 0x02, 0x04, 0, 0, 0, { 0, 0, 0, 0 }, 1792, -256, -896, 1024, 47 },
    { LIST_END },
};
/* clang-format on */

/* 0x800FDDCC */
GroupSpawn g_kimotomaCavernsSpawnGroup6[2] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x77, 0, 0, 1, { 0, 0, 0, 0 }, 512, -256, 768, 0, 49 },
    { LIST_END },
};

/* 0x800FDDFC */
GroupSpawn g_kimotomaCavernsSpawnGroup7[4] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x04, 0, 0, 1, { 0, 0, 0, 0 }, 256, 0, -256, 3072, 57 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x04, 0, 0, 1, { 0, 0, 0, 0 }, 256, 0, 256, 3072, 58 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_MODEL, 0x02, 0x45, 0, 1, 0, { 0, 0, 0, 0 }, -1536, -256, 0, 1024, 59 },
    { LIST_END },
};

/* 0x800FDE5C */
GroupSpawn g_kimotomaCavernsSpawnGroup8[5] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x15, 1, 3, 0, { 0, 0, 0, 0 }, 512, 0, 512, 1024, 65 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x19, 0, 0, 1, { 0, 0, 0, 0 }, 1280, 0, 1280, 1024, 66 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x19, 0, 0, 1, { 0, 0, 0, 0 }, 1280, 0, -256, 1024, 67 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x19, 0, 0, 1, { 0, 0, 0, 0 }, -256, 0, -256, 2048, 68 },
    { LIST_END },
};

/* 0x800FDF00 */
GroupSpawn g_kimotomaCavernsLayout2SpawnGroup0[8] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x04, 0, 0, 1, { 0, 0, 0, 0 }, -2304, 0, 384, 3072, 1 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x04, 0, 0, 1, { 0, 0, 0, 0 }, -2304, 0, 640, 3072, 2 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x19, 0, 0, 1, { 0, 0, 0, 0 }, 3200, 0, 1280, 0, 3 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x19, 0, 0, 1, { 0, 0, 0, 0 }, 2880, 0, 2816, 0, 4 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x19, 0, 0, 1, { 0, 0, 0, 0 }, 1536, 0, 3584, 3072, 5 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_MODEL, 0x02, 0x04, 0, 0, 0, { 0, 0, 0, 0 }, 3072, -256, 3584, 0, 6 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_MODEL, 0x02, 0x04, 0, 0, 0, { 0, 0, 0, 0 }, 0, -256, 3584, 3072, 7 },
    { LIST_END },
};

/* 0x800FDFC0 */
GroupSpawn g_kimotomaCavernsLayout2SpawnGroup2[5] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x77, 0, 0, 1, { 3, 0, 0, 0 }, 1536, -128, 0, 3072, 17 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x77, 0, 0, 1, { 3, 0, 0, 0 }, -1536, -256, 0, 2048, 18 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x77, 0, 0, 1, { 3, 0, 0, 0 }, -512, -128, 768, 3072, 19 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x77, 0, 0, 1, { 3, 0, 0, 0 }, 512, -256, -512, 3072, 20 },
    { LIST_END },
};

/* 0x800FE038 */
GroupSpawn g_kimotomaCavernsLayout2SpawnGroup3[7] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x04, 0, 0, 1, { 0, 0, 0, 0 }, 0, 0, -4096, 3584, 25 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x04, 0, 0, 1, { 0, 0, 0, 0 }, -1536, -256, 1280, 0, 26 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x15, 1, 4, 0, { 0, 0, 0, 0 }, -1536, 0, -1024, 0, 27 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x19, 0, 0, 1, { 0, 0, 0, 0 }, -1536, 0, 3584, 0, 28 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x19, 0, 0, 1, { 0, 0, 0, 0 }, -1536, 0, 4864, 0, 29 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x19, 0, 0, 1, { 0, 0, 0, 0 }, -256, 0, 4992, 1024, 30 },
    { LIST_END },
};

/* clang-format off */
/* 0x800FE0E0 */
GroupSpawn g_kimotomaCavernsLayout2SpawnGroup5[7] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x19, 0, 0, 1, { 0, 0, 0, 0 }, -1792, 0, -256, 512, 41 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x19, 0, 0, 1, { 0, 0, 0, 0 }, -1280, 0, -1792, 1024, 42 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x19, 0, 0, 1, { 0, 0, 0, 0 }, -768, 0, -768, 1024, 43 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x15, 1, 4, 0, { 0, 0, 0, 0 }, 2560, 0, 2048, 0, 44 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_MODEL, 0x02, 0x04, 0, 0, 0, { 0, 0, 0, 0 }, 2688, -256, -2816, 2048, 45 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_MODEL, 0x02, 0x04, 0, 0, 0, { 0, 0, 0, 0 }, 2432, -256, -2304, 2048, 46 },
    { LIST_END },
};
/* clang-format on */

/* 0x800FE188 */
GroupSpawn g_kimotomaCavernsLayout2SpawnGroup7[3] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x15, 1, 3, 0, { 0, 0, 0, 0 }, 1536, 0, 0, 0, 57 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_MODEL, 0x02, 0x45, 0, 1, 0, { 0, 0, 0, 0 }, -1536, -256, 0, 1024, 58 },
    { LIST_END },
};

/* 0x800FE1D0 */
GroupSpawn g_kimotomaCavernsLayout2SpawnGroup8[5] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x04, 0, 0, 1, { 0, 0, 0, 0 }, 512, 0, -1280, 2048, 65 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x77, 0, 0, 1, { 2, 0, 0, 0 }, 768, -128, 1280, 1024, 66 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x77, 0, 0, 1, { 2, 0, 0, 0 }, 0, -128, 512, 2048, 67 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x77, 0, 0, 1, { 2, 0, 0, 0 }, 0, -256, -512, 3072, 68 },
    { LIST_END },
};

/* 0x800FE274 */
GroupSpawn g_kimotomaCavernsLayout3SpawnGroup0[9] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x15, 1, 3, 0, { 0, 0, 0, 0 }, -1024, 0, 0, 0, 1 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x19, 0, 0, 1, { 0, 0, 0, 0 }, -2048, 0, 0, 3584, 2 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x19, 0, 0, 1, { 0, 0, 0, 0 }, -512, 0, 1536, 0, 3 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x19, 0, 0, 1, { 0, 0, 0, 0 }, 0, 0, 0, 512, 4 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x19, 0, 0, 1, { 0, 0, 0, 0 }, 2880, 0, 2816, 0, 5 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x19, 0, 0, 1, { 0, 0, 0, 0 }, 3200, 0, 1792, 0, 6 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x15, 1, 4, 0, { 0, 0, 0, 0 }, 0, 0, 3584, 3072, 7 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x04, 0, 0, 1, { 0, 0, 0, 0 }, -1280, 0, 3584, 3072, 8 },
    { LIST_END },
};

/* 0x800FE34C */
GroupSpawn g_kimotomaCavernsLayout3SpawnGroup2[4] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x76, 0, 0, 0, { 0, 0, 0, 0 }, -1024, -256, 0, 3072, 17 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x77, 0, 0, 1, { 1, 0, 0, 0 }, -256, -128, -768, 3072, 18 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x77, 0, 0, 1, { 1, 0, 0, 0 }, 1024, -256, 768, 0, 19 },
    { LIST_END },
};

/* 0x800FE3AC */
GroupSpawn g_kimotomaCavernsLayout3SpawnGroup3[6] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x19, 0, 0, 1, { 0, 0, 0, 0 }, -512, 0, -4096, 3072, 25 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x19, 0, 0, 1, { 0, 0, 0, 0 }, -1536, 0, -3072, 3072, 26 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x04, 0, 0, 1, { 0, 0, 0, 0 }, -1536, 0, -1536, 0, 27 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x15, 1, 3, 0, { 0, 0, 0, 0 }, -1536, 0, 0, 0, 28 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x15, 1, 3, 0, { 0, 0, 0, 0 }, -1536, -256, 1280, 0, 29 },
    { LIST_END },
};

/* 0x800FE43C */
GroupSpawn g_kimotomaCavernsLayout3SpawnGroup4[3] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x19, 0, 0, 1, { 0, 0, 0, 0 }, -1024, 0, -512, 3072, 33 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x19, 0, 0, 1, { 0, 0, 0, 0 }, -512, 0, 512, 3072, 34 },
    { LIST_END },
};

/* 0x800FE484 */
GroupSpawn g_kimotomaCavernsLayout3SpawnGroup5[7] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x15, 1, 3, 0, { 0, 0, 0, 0 }, -1536, 0, -1024, 1024, 41 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x04, 0, 0, 1, { 0, 0, 0, 0 }, 0, 0, -1024, 1024, 42 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x15, 1, 4, 0, { 0, 0, 0, 0 }, 2560, 0, -1024, 1024, 43 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x19, 0, 0, 1, { 0, 0, 0, 0 }, 2560, 0, -2560, 2048, 44 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x19, 0, 0, 1, { 0, 0, 0, 0 }, 2688, 0, 256, 0, 45 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x19, 0, 0, 1, { 0, 0, 0, 0 }, 2432, 0, 1792, 0, 46 },
    { LIST_END },
};

/* 0x800FE52C */
GroupSpawn g_kimotomaCavernsLayout3SpawnGroup7[3] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_MODEL, 0x02, 0x45, 0, 1, 0, { 0, 0, 0, 0 }, -1536, -256, 0, 1024, 57 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x15, 1, 4, 0, { 0, 0, 0, 0 }, 1536, 0, 1024, 0, 58 },
    { LIST_END },
};

/* 0x800FE574 */
GroupSpawn g_kimotomaCavernsLayout3SpawnGroup8[4] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x15, 1, 4, 0, { 0, 0, 0, 0 }, 768, 0, 1536, 0, 65 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x19, 0, 0, 1, { 0, 0, 0, 0 }, 256, 0, -768, 1536, 66 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x19, 0, 0, 1, { 0, 0, 0, 0 }, 1280, 0, -256, 1280, 67 },
    { LIST_END },
};

/* 0x800FEE70 */
extern TreasureChestContents g_treasureChestContents0[76];

/* 0x800FF150 */
extern uint8_t g_mimicWakeSteps[8];

/* 0x800FF768 */
extern signed char g_areaTransitionSceneDirections[8];

/* 0x800FF788 */
extern SceneWord g_eventScene14CameraScript0[10];

/* 0x800FF7B0 */
extern SceneWord g_eventScene14CameraScript1[10];

/* 0x800FF7D8 */
extern SceneWord g_eventScene14CameraScript2[10];

/* 0x800FF800 */
extern SceneWord g_eventScene14CameraScript3[10];

/* 0x800FF854 */
extern uint16_t g_commonMapRoomCells0[8];

/* 0x800FF8F8 */
extern uint16_t g_commonMapRoomCells2[12];

/* The tables a load of their file puts back */
const FileTable g_fileTables_stage_kimotoma_caverns_2_data[] = {
    {"DAT/ST50T.BIN", (void *)&g_kimotomaCavernsStageSmallEntityStates, sizeof(g_kimotomaCavernsStageSmallEntityStates)},
    {0},
};
