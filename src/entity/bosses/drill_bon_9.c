#include "entity.h"
#include "flag_names.h"
#include "game_functions.h"
#include "game_globals.h"
#include "zimmerman_glyde_gun.h"
#include "effects_small.h"
#include "event_scene.h"
#include "game_macros.h"
#include "scalar_types.h"
#include "scene_entity_functions.h"
#include "state_tables.h"

/* 0x800F312C */
int Zimmerman_TakeDamage(Actor *self)
{
    int value;
    uint32_t hit;
    uint32_t damage;
    int hitResult;
    ZimmermanData *data = (ZimmermanData *)&self->data;
    hitResult = 0;
    hit = ZIMMERMAN_DATA(self)->hit.flags;
    damage = hit & 0xfff;
    if (((data->status & ZIMMERMAN_IGNORES_HITS) != 0) || (g_eventSceneFlags != 0)) {
        return 0;
    }
    if (damage != 0) {
        value = 0x8d;
        if (data->damageTaken + damage >= 72) {
            hitResult = 1;
        } else {
            data->damageTaken += (char)damage;
        }
        if ((hit & HIT_HEAVY) != 0) {
            hitResult = 1;
            value = 0x8e;
        }
        self->tint = ENTITY_TINT_FLASH;
        PlaySoundAt(value, &self->position.coordinates);
        value = AddEntityLife(self, -damage);
        if (value != 0) {
            hitResult = 2;
        }
    }
    return hitResult;
}

extern ActorSceneFunc g_drillBonVariant2SceneMoves[];

/* 0x800F0BC8 */
void DrillBon_Variant2_RunVariant(Actor *self, EventScene *scene)
{
    g_drillBonVariant2SceneMoves[self->variant](self, &g_eventScene);
}
