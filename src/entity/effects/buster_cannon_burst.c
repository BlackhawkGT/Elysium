#include "buster_cannon_burst.h"
#include "entity.h"
#include "fixed_point.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "scalar_types.h"
#include "scene_data.h"
#include "shop_menu.h"
#include "stage_sparks.h"
#include "wrapped_weapon_updates.h"

/* 0x8010AAD0 */
void BusterCannonBurst_ExpandAndFlare(Model *self, signed char *sparks)
{
    int16_t timeLeft = self->spawn.values.spawnValue2;
    if (timeLeft) {
        --timeLeft;
        self->spawn.values.spawnValue2 = timeLeft;
        DrawBusterCannonBurst(self, sparks, ((int)(uint16_t)self->spawn.values.spawnValue * (18 - timeLeft)) >> 4);
        BusterCannonBurst_DrawFlare(self, sparks);
        return;
    }
    RemoveModel(self);
}
