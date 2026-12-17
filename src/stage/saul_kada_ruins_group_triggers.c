#include "effects_small.h"
#include "entity.h"
#include "fixed_point.h"
#include "flag_names.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "menu_data.h"
#include "minimap_runtime_state.h"
#include "scalar_types.h"
#include "stage_data.h"
#include "state_tables.h"
#include "world_functions.h"
#include "saul_kada_group_triggers.h"
#include "player_struct.h"
#include "entity_variant_dispatch.h"
#include "item_ids.h"
#include "items.h"

/* 0x800F681C */
void InitializeSaulKadaRuinsAGroupTrigger(SmallEntity *trigger)
{
    ZeroWordRange(&trigger->data, &trigger->data.words[1]);
    if (IsGameFlagSet(ITEM_FLAG_BASE + ITEM_FIRST_FLOOR_KEY))
        SAUL_KADA_GROUP_TRIGGER_DATA(trigger)->startFlagSet = 1;
    else
        SAUL_KADA_GROUP_TRIGGER_DATA(trigger)->startFlagSet = 0;
    if (!IsGameFlagSet(FLAG_SAUL_KADA_RUINS_KEY_FOUND))
        trigger->state = 1;
    else
        trigger->state = 2;
    trigger->step = 0;
    trigger->phase = 0;
    trigger->subPhase = 0;
}

/* 0x800F9D1C */
void InitializeSaulKadaRuinsBGroupTrigger(SmallEntity *trigger)
{
    ZeroWordRange(&trigger->data, &trigger->data.words[1]);
    if (IsGameFlagSet(FLAG_SAUL_KADA_RUINS_CENTRAL_DOORS_UNLOCKED))
        SAUL_KADA_GROUP_TRIGGER_DATA(trigger)->startFlagSet = 1;
    else
        SAUL_KADA_GROUP_TRIGGER_DATA(trigger)->startFlagSet = 0;
    if (!IsGameFlagSet(FLAG_SAUL_KADA_RUINS_KEY_FOUND))
        trigger->state = 1;
    else
        trigger->state = 2;
    trigger->step = 0;
    trigger->phase = 0;
    trigger->subPhase = 0;
}

/* 0x800F75B8 */
void InitializeSaulKadaRuinsEGroupTrigger(SmallEntity *trigger)
{
    ZeroWordRange(&trigger->data, &trigger->data.words[1]);
    if (IsGameFlagSet(FLAG_SAUL_KADA_RUINS_SECURITY_C_RELEASED))
        SAUL_KADA_GROUP_TRIGGER_DATA(trigger)->startFlagSet = 1;
    else
        SAUL_KADA_GROUP_TRIGGER_DATA(trigger)->startFlagSet = 0;
    if (!IsGameFlagSet(FLAG_SAUL_KADA_RUINS_KEY_FOUND))
        trigger->state = 1;
    else
        trigger->state = 2;
    trigger->step = 0;
    trigger->phase = 0;
    trigger->subPhase = 0;
}

/* 0x800F9DC4 */
void SaulKadaRuinsB_StartGroup0(SmallEntity *trigger)
{
    if (!IsGameFlagSet(FLAG_SAUL_KADA_RUINS_SECURITY_B_RELEASED) ||
        !IsGameFlagSet(FLAG_SAUL_KADA_RUINS_SECURITY_C_RELEASED)) {
        if (!trigger->step) {
            SpawnTriggerGroup(0);
            trigger->step = 1;
        }
    }
}

/* 0x800F76E8 */
void SaulKadaRuinsE_SpawnGroup4Once(SmallEntity *trigger)
{
    if (!trigger->step) {
        SpawnTriggerGroup(4);
        trigger->step = 1;
    }
}

/* 0x800F7728 */
void SpawnTriggerGroup5Once(SmallEntity *trigger)
{
    if (!trigger->step) {
        SpawnTriggerGroup(5);
        trigger->step = 1;
    }
}

/* 0x800F78D4 */
void SpawnTriggerGroup6Once(SmallEntity *trigger)
{
    if (!trigger->step) {
        SpawnTriggerGroup(6);
        trigger->step = 1;
    }
}

/* 0x800F6B84 */
void SpawnTriggerGroup0Once(SmallEntity *trigger)
{
    if (!trigger->step) {
        SpawnTriggerGroup(0);
        trigger->step = 1;
    }
}

/* 0x800F6BC4 */
void SaulKadaRuins_SpawnGroup3Once(SmallEntity *trigger)
{
    if (!trigger->step) {
        SpawnTriggerGroup(3);
        trigger->step = 1;
    }
}

/* 0x800F9F84 */
void SaulKadaRuinsB_SpawnGroup1Once(SmallEntity *trigger)
{
    if (!trigger->step) {
        SpawnTriggerGroup(1);
        trigger->step = 1;
    }
}

/* 0x800F6C44 */
void SaulKadaRuinsA_StartGroup6Or7ByX(SmallEntity *trigger)
{
    Player *player = &g_player;
    if (!trigger->step) {
        if (player->position.components.x.parts.units > 8192) {
            SpawnTriggerGroup(6);
            trigger->step = 1;
            return;
        }
        SpawnTriggerGroup(7);
        trigger->step = 1;
    }
}

/* 0x800FD0C0 */
void PokteCavernsA_SpawnGroup8Once(SmallEntity *trigger)
{
    if (!trigger->step) {
        SpawnTriggerGroup(8);
        trigger->step = 1;
    }
}

extern SmallEntityFunc g_kimotomaCSpawnerStates[];

/* 0x800F0E90 */
void UpdateKimotomaCSpawner(SmallEntity *self)
{
    g_kimotomaCSpawnerStates[self->state](self);
}

extern SmallEntityFunc g_saulKadaRuinsAGroupTriggerVariants[];

/* 0x800F6888 */
void RunSaulKadaRuinsAGroupTrigger(SmallEntity *self)
{
    ENTITY_HANDLER(self, g_saulKadaRuinsAGroupTriggerVariants, variant)(self);
}

extern SmallEntityFunc g_saulKadaRuinsBGroupTriggerVariants[];

/* 0x800F9D88 */
void RunSaulKadaRuinsBGroupTrigger(SmallEntity *self)
{
    ENTITY_HANDLER(self, g_saulKadaRuinsBGroupTriggerVariants, variant)(self);
}

extern SmallEntityFunc g_saulKadaRuinsCGroupTriggerVariants[];

/* 0x800FF8E8 */
void RunSaulKadaRuinsCGroupTrigger(SmallEntity *self)
{
    ENTITY_HANDLER(self, g_saulKadaRuinsCGroupTriggerVariants, variant)(self);
}

extern SmallEntityFunc g_saulKadaRuinsEGroupTriggerVariants[];

/* 0x800F7624 */
void RunSaulKadaRuinsEGroupTrigger(SmallEntity *self)
{
    ENTITY_HANDLER(self, g_saulKadaRuinsEGroupTriggerVariants, variant)(self);
}

extern SmallEntityFunc g_saulKadaRuinsCGroupTriggerStates[];

/* 0x800FF878 */
void UpdateSaulKadaRuinsCGroupTrigger(SmallEntity *self)
{
    g_saulKadaRuinsCGroupTriggerStates[self->state](self);
}
