#include "entity.h"
#include "fixed_point.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_records.h"
#include "models_misc.h"
#include "scalar_types.h"

/* 0x800F6E38 */
void GlydeBomb_RunDroppedSteps(Model *self)
{
    g_glydeBombDroppedSteps[self->step](self);
    CheckGlydeBombMapCollision(self);
    if (TryPlayerLiftEntity(self, 0)) {
        ENTITY_START_STATE(self, 2);
        GLYDE_BOMB_DATA(self)->flags |= GLYDE_BOMB_NO_HIT_SPHERE | GLYDE_BOMB_CARRIED;
    }
}
