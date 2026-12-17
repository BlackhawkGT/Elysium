#include "flag_names.h"
#include "entity.h"
#include "fixed_point.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "scalar_types.h"
#include "entity_animation_functions.h"

/* 0x800AFCF4 */
void Birdbot_AttachModel(Actor *self)
{
    if (AttachEntityModelVariant(self, &self->variant)) {
        if (*(signed char *)&self->spawn.settings.spawnSetting)
            self->flags &= 0xF7;
        self->scale.x = 2048;
        self->scale.y = 2048;
        self->scale.z = 2048;
        SetPrimaryAnimationFrameAndUpdate(self, 1, 0);
        ENTITY_START_STATE(self, 1);
    }
}
