#include "attached_glow_states.h"
#include "entity.h"
#include "fixed_point.h"
#include "flag_names.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "scalar_types.h"
#include "scene_packed_projection.h"
#include "state_tables.h"

/* 0x800F6888 */
void AttachedGlow_FadeIn(Unit *unit)
{
    switch (unit->step) {
        case 0:
            ATTACHED_GLOW_DATA(unit)->brightness = ATTACHED_GLOW_DATA(unit)->timer;
            if (++ATTACHED_GLOW_DATA(unit)->timer > 15) {
                ATTACHED_GLOW_DATA(unit)->timer = 0;
                unit->step++;
            }
            break;
        case 1:
            ATTACHED_GLOW_DATA(unit)->brightness = 15;
            if (++ATTACHED_GLOW_DATA(unit)->timer > 12) {
                ATTACHED_GLOW_DATA(unit)->timer = 0;
                unit->step++;
            }
            break;
        case 2:
            ATTACHED_GLOW_DATA(unit)->brightness = 14 - (ATTACHED_GLOW_DATA(unit)->timer >> 2);
            if (++ATTACHED_GLOW_DATA(unit)->timer > 8) {
                ATTACHED_GLOW_DATA(unit)->timer = 0;
                unit->step++;
            }
            break;
        default:
            ATTACHED_GLOW_DATA(unit)->brightness = 12;
            break;
    }
    DrawAttachedGlowPair(unit);
}

/* 0x800F6818 */
void AttachedGlow_RunVariant(Unit *unit)
{
    /* Dead code - this stack space is never used. */
    uint8_t unused[8];
    AttachedEntityWork *attachment = &((AttachedEntityData *)unit)->attachment.work;
    g_attachedGlowVariants[unit->variant](unit);
    if (attachment->owner && *(signed char *)attachment->owner == 0)
        unit->state = 2;
}

/* 0x800F67F4 */
void AttachedGlow_Init(Unit *unit)
{
    g_mapScaleShift = 0;
    ATTACHED_GLOW_DATA(unit)->timer = 0;
    unit->spawnFlags |= SPAWN_LATE_UPDATE;
    unit->state = 1;
}

extern UnitFunc g_attachedGlowStates[];

/* 0x800F67B8 */
void UpdateAttachedGlow(Unit *self)
{
    g_attachedGlowStates[self->state](self);
}
