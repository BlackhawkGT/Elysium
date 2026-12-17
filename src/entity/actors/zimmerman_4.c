#include "entity.h"
#include "fixed_point.h"
#include "flag_names.h"
#include "game_globals.h"
#include "player.h"
#include "scalar_types.h"
#include "zimmerman_glyde_gun.h"

/* 0x800F2F7C */
void ReleaseHeldModel(Actor *self, ZimmermanData *data)
{
    Model *heldModel;
    heldModel = &g_models[data->crate];
    if ((heldModel->flags & ENTITY_ACTIVE) != 0) {
        heldModel->spawn.settings.spawnSetting = 2;
        heldModel->velocity.y = 0;
        heldModel->velocity.z = 0;
        heldModel->rotation.heading = self->rotation.heading;
        data->status &= ~ZIMMERMAN_CARRYING_CRATE;
    }
}
