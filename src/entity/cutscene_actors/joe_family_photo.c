#include "angles.h"
#include "callbacks.h"
#include "callbacks_entity.h"
#include "drache_ships.h"
#include "effects_small.h"
#include "entity.h"
#include "entity_dispatch.h"
#include "fixed_point.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "map_piece.h"
#include "models_misc.h"
#include "player_position_words.h"
#include "player_views.h"
#include "scalar_types.h"
#include "scene_data.h"
#include "sera.h"
#include "stage_data.h"
#include "world_functions.h"

extern ModelFunc g_joeFamilyPhotoStates[];

/* 0x800EAB9C */
void JoeFamilyPhoto_Init(Model *self)
{
    if (!AttachEntityModelVariant(self, &self->variant)) {
        RemoveModel(self);
        return;
    }
    self->position.components.x.parts.units = 216;
    self->position.components.y.parts.units = -168;
    self->position.components.z.parts.units = 192;
    self->rotation.pitch = 424;
    self->rotation.heading = ANGLE_180;
    self->rotation.roll = 0;
    self->state = 1;
    JoeFamilyPhoto_RunScene(self);
}

/* 0x800EAC14 */
void JoeFamilyPhoto_RunScene(Model *self)
{
    /* Dead code - this stack space is never used. */
    uint8_t unused[8];

    switch (self->step) {
        case 0:
            if ((signed char)self->spawn.settings.spawnSetting2 != 0)
                self->step = 1;
            return;
        case 1:
            self->spawn.settings.spawnSetting2 = 0;
            FIObjectPlaced(self); /* frame interpolation */
            self->position.components.x.parts.units = -32;
            self->position.components.y.parts.units = -448;
            self->position.components.z.parts.units = 120;
            self->rotation.pitch = 0;
            self->rotation.heading = 3328;
            self->rotation.roll = -256;
            EFFECT_MODEL_DATA(self)->extra.timer = 0;
            self->scale.x = 2048;
            self->scale.y = 2048;
            self->scale.z = 2048;
            self->step = 2;
            /* fall through */
        case 2:
            self->position.components.y.value += 0x60000;
            self->rotation.roll += 10;
            self->rotation.heading += 16;
            if ((signed char)self->spawn.settings.spawnSetting2 != 0)
                self->step = 3;
            return;
        case 3:
            FIObjectPlaced(self); /* frame interpolation */
            self->position.components.x.parts.units = -24;
            self->position.components.y.parts.units = -16;
            self->position.components.z.parts.units = 80;
            self->rotation.pitch = 3082;
            self->rotation.heading = 3840;
            self->rotation.roll = 0;
            EFFECT_MODEL_DATA(self)->extra.timer = 4;
            self->step = 4;
            return;
        case 4:
            self->position.components.x.value += 0x20000;
            self->position.components.z.value -= 0x30000;
            self->position.components.y.value += 0x10000;
            self->rotation.pitch -= 2;
            self->rotation.heading -= 2;
            --EFFECT_MODEL_DATA(self)->extra.timer;
            if (EFFECT_MODEL_DATA(self)->extra.timer == 0)
                self->step = 5;
            return;
        case 5:
            return;
    }
}

/* 0x800EAB60 */
void UpdateJoeFamilyPhoto(Model *self)
{
    ENTITY_HANDLER(self, g_joeFamilyPhotoStates, state)(self);
}

/* 0x800EAD8C */
void JoeFamilyPhoto_DoNothing(Model *self)
{
}

/* 0x800EAD94 */
void JoeFamilyPhoto_DoNothing2(Model *self)
{
}
