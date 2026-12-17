#include "entity_views.h"
#include "defense_area_barrier_states.h"
#include "defense_area_barrier.h"
#include "struct_copies.h"
#include "callbacks.h"
#include "callbacks_entity.h"
#include "entity.h"
#include "fixed_point.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "map_piece.h"
#include "menu_data.h"
#include "minimap_runtime_state.h"
#include "player_position_words.h"
#include "player_views.h"
#include "scalar_types.h"
#include "stage_data.h"
#include "weapon_functions.h"
#include "world_functions.h"
#include "entity_allocators.h"
#include "entity_animation_functions.h"

/* 0x800F24B4 */
void DefenseAreaBarrier_Init(Model *self)
{
    Model *child;
    int i;
    if (AttachEntityModelDefault(self) == 0)
        return;
    self->collisionShape = g_defenseAreaBarrierCollisionShape;
    ZeroWordRange(&self->data, &self->data.words[3]);
    ENTITY_START_STATE(self, 1);
    if (self->variant == 0) {
        for (i = 1; i < 4; i++) {
            child = CreateStageModel();
            if (child != 0) {
                child->flags = 3;
                child->type = 0x31;
                child->variant = (uint8_t)i;
                child->position.coordinates = self->position.coordinates;
                COPY_FACING(child->rotation, self->rotation);
            }
        }
    }
    self->rotation.pitch = 0;
    self->rotation.heading = (uint16_t)((unsigned)self->variant << 10);
    self->rotation.roll = 0;
    MoveEntityLocal((struct EntityBody *)self, 0, 0, -7168);
    SetSecondaryMotionModeBits(self, 1, 1);
}

/* 0x800F2440 */
void UpdateDefenseAreaBarrier(Model *self)
{
    *(WorldPoint *)&self->previousPosition = *(WorldPoint *)&self->position;
    MODEL_DATA(self)->facing.previous = MODEL_DATA(self)->facing.current;
    g_defenseAreaBarrierStates[self->state](self);
}

/* 0x800F25C4 */
void DefenseAreaBarrier_Block(Model *self)
{
    QueueCollisionProbe(self, 1, 0, 0);
}
