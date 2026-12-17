#include "spinning_platform.h"
#include "callbacks_entity.h"
#include "entity.h"
#include "fixed_point.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "menu_data.h"
#include "player_views.h"
#include "scalar_types.h"
#include "stage_data.h"
#include "state_tables.h"
#include "weapon_functions.h"
#include "world_functions.h"

/* 0x800FAC74 */
void SpinningPlatform_Variant2_Init(Model *self)
{
    if (!AttachEntityModelVariant(self, g_spinningPlatformVariant2Models)) {
        RemoveModel(self);
        return;
    }
    self->maxLife = 1;
    self->life = 1;
    self->airborne = 1;
    *(uint32_t *)&self->velocity = 0;
    *(uint32_t *)&self->velocity.z = 0;
    self->rotation.roll = 0;
    self->rotation.pitch = 0;
    self->onEntity = 0;
    self->collisionShape = &g_spinningPlatformVariant2CollisionShape;
    self->extraCollisionShapes = 0;
    self->extraCollisionShapeCount = 0;
    ZeroWordRange(&self->data, &self->data.words[3]);
    ENTITY_START_STATE(self, 1);
}
