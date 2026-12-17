#include "items.h"
#include "message_ids.h"
#include "models_props.h"
#include "hit_record.h"
#include "item_ids.h"
#include "entity.h"
#include "game_functions.h"
#include "game_globals.h"
#include "machine_functions.h"
#include "game_macros.h"
#include "drache_ships.h"
#include "glyde_drache_drops.h"
#include "random.h"
#include "angles.h"
#include "struct_copies.h"
#include "scene_actors.h"
#include "flag_names.h"
#include "machines_small.h"
#include "servbot_mole.h"

/* 0x800F068C */
void SaulKadaRuinsDoorKey_WaitForPickup(Model *self)
{
    ShortVector center;
    /* Dead code - this stack space is never used. */
    uint8_t unused[8];
    RuinsKeyData *hit = RUINS_KEY_DATA(self);

    if ((*(uint32_t *)hit & HIT_TOUCH) != 0) {
        BeginDialogueWithEntity((EntityBody *)self, 0x20000, 0, MESSAGE_SAUL_KADA_RUINS_D_GOT_DOOR_KEY);
        SetGameFlag(ITEM_FLAG_BASE + ITEM_FIRST_FLOOR_KEY);
        RemoveModelState(self);
        return;
    }
    g_saulKadaRuinsDoorKeySteps[(uint8_t)self->step](self);
    hit->activity.collision.x = self->previousPosition.x.parts.units;
    hit->activity.collision.z = self->previousPosition.z.parts.units;
    *(uint32_t *)hit = 0;
    center.x = self->position.components.x.parts.units;
    center.y = self->position.components.y.parts.units;
    center.z = self->position.components.z.parts.units;
    AddHitSphere(&center.x, &hit->activity.collision, (uint32_t)(uint8_t)self->index << 24 | 0x600019, HIT_ATTACK);
}
