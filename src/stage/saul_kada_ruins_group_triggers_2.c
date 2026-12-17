#include "entity.h"
#include "game_functions.h"
#include "saul_kada_group_triggers.h"
#include "game_macros.h"
#include "state_tables.h"
#include "entity_variant_dispatch.h"

/* 0x800F7768 */
void SaulKadaRuinsE_StartGroup6Or7(SmallEntity *trigger)
{
    if (!trigger->step) {
        if (!SAUL_KADA_GROUP_TRIGGER_DATA(trigger)->startFlagSet) {
            SpawnTriggerGroup(6);
            trigger->step = 1;
            return;
        }
        SpawnTriggerGroup(7);
        trigger->step = 1;
    }
}

extern SmallEntityFunc g_saulKadaRuinsESpawnerVariants[];

/* 0x800F77BC */
void SaulKadaRuinsE_RunSpawnerKind(SmallEntity *self)
{
    ENTITY_HANDLER(self, g_saulKadaRuinsESpawnerVariants, variant)(self);
}

extern SmallEntityFunc g_saulKadaRuinsAGroupTriggerStates[];

/* 0x800F67E0 */
void UpdateSaulKadaRuinsAGroupTrigger(SmallEntity *self)
{
    g_saulKadaRuinsAGroupTriggerStates[self->state](self);
}
