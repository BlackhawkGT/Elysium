#include "callbacks_entity.h"
#include "common_unit_work.h"
#include "effects_small.h"
#include "entity.h"
#include "entity_stats.h"
#include "fixed_point.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "geetz_wingtip_trail_work.h"
#include "player.h"
#include "position_math_functions.h"
#include "scalar_types.h"
#include "state_tables.h"
#include "struct_copies.h"

/* 0x800EBA54 */
void PaperAirplane_Glide(Model *self)
{
    int16_t angle;
    switch (self->step) {
        case 0:
            break;
        case 1:
            ++self->step;
            break;
        case 2:
            self->rotation.roll += 64;
            if (self->rotation.roll >= 192) {
                ++self->step;
                self->phase = 5;
            }
            break;
        case 3:
            if (--self->phase == 0)
                ++self->step;
            break;
        case 4:
            self->rotation.roll -= 64;
            if (self->rotation.roll < -192) {
                self->step = 1;
                self->phase = 5;
            }
            break;
    }
    if (self->step == 0)
        return;
    angle = self->rotation.pitch;
    if (angle < 256)
        self->rotation.pitch = angle + 4;
    else if (angle > 256)
        self->rotation.pitch = angle - 4;
    MovePositionByRotation(&self->position.coordinates, &self->rotation, 0, 0, -80);
}

/* 0x800EB9B4 */
void PaperAirplane_Init(Model *self)
{
    int state;
    EntityStats *stats;
    int life;
    int attached;
    attached = AttachEntityModelVariant(self, &self->variant);
    if (attached == 0) {
        RemoveModel(self);
        return;
    }
    self->flags |= ENTITY_VISIBLE;
    self->airborne = 0;
    self->onEntity = 0;
    self->mapCollision = 0;
    self->entityCollision = 0;
    stats = VariantStatsOf(self->type);
    state = self->state;
    life = (uint16_t)stats->life << 1;
    self->state = state + 1;
    self->step = 0;
    ENTITY_RESET_PHASE(self);
    self->rotation.pitch = -96;
    self->rotation.roll = 0;
    self->maxLife = life;
    self->life = life;
}

extern void (*g_paperAirplaneStates[])(Model *self);

/* 0x800EB930 */
void UpdatePaperAirplane(Model *self)
{
    self->previousPosition = self->position.coordinates;
    SAVE_PREVIOUS_FACING(self);
    self->wasAirborne = self->airborne;
    self->wasOnEntity = self->onEntity;
    g_paperAirplaneStates[self->state](self);
}
