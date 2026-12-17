#include "machine_functions.h"
#include "flag_names.h"
#include "entity.h"
#include "entity_views.h"
#include "game_functions.h"
#include "glyde_tank_movement.h"
#include "tanks.h"
#include "entity_stats.h"
#include "game_globals.h"
#include "player.h"
#include "model_part_transform_views.h"

/* 0x800ED820 */
void GlydeTank_SetHomeCell(Actor *self)
{
    GlydeTankData *data = GLYDE_TANK_DATA(self);
    GlydeTank_InitMotion(self);
    data->homeCellX = 32;
    data->homeCellZ = 30;
    self->step = 1;
    ENTITY_RESET_PHASE(self);
}

/* 0x800EE6F8 */
uint32_t GlydeTank_MoveAndFollowGround(Actor *self)
{
    GlydeTankData *data = GLYDE_TANK_DATA(self);
    short entityFloorHeight;
    int collisionTest;
    uint32_t result;
    data->moveEvents &= ~1;
    collisionTest = TestEntityMapCollision(self);
    if (collisionTest < 0) {
        result = MoveEntityWithMapCollision((struct EntityBody *)self);
        if ((int)result < 0) {
            self->position.coordinates = self->previousPosition;
        }
        if ((result & 0xf00) != 0) {
            data->moveEvents |= 1;
        }
    }
    entityFloorHeight = GetEntityFloorHeight(self);
    self->position.components.y.parts.units = entityFloorHeight + 16;
    if ((data->actionFlags & 4) == 0) {
        result = GlydeTank_GetGroundPitch(self, 0);
        data->groundPitch = (short)result;
        result = GlydeTank_GetGroundRoll(self, 0);
        data->groundRoll = (short)result;
    } else {
        result = GlydeTank_GetGroundPitch(self, 1);
        data->groundPitch = (short)result;
    }
    return 0;
}

/* 0x800ED4DC */
void GlydeTank_Init(Actor *self)
{
    /* Dead code - this stack space is never used. */
    uint8_t unused[8];
    uint8_t display;
    GlydeTankData *data = GLYDE_TANK_DATA(self);
    EntityStats *stats;
    int attached;
    int life;
    self->flags |= ENTITY_VISIBLE;
    attached = AttachEntityModelDefault(self);
    if (attached == 0) {
        ClearCollisionLinksForOwner(self);
        RemoveActor(self);
        return;
    }
    self->previousAnimation = ANIMATION_NONE;
    self->animation = 0;
    self->rotation.pitch = 0;
    self->rotation.roll = 0;
    stats = EntityStatsOf(self->type);
    life = stats->life;
    *(uint32_t *)&self->velocity = 0;
    *(uint32_t *)&self->velocity.z = 0;
    self->rotation.roll = 0;
    self->rotation.pitch = 0;
    self->moveHeading = 0;
    self->collisionShape = g_glydeTankCollisionShape;
    self->extraCollisionShapes = 0;
    self->extraCollisionShapeCount = 0;
    self->airborne = 0;
    self->onEntity = 0;
    self->groundEntity = 0;
    self->entityCollision = 0;
    self->maxLife = life << 2;
    self->life = life << 2;
    ZeroWordRange(&self->data, &self->data.words[7]);
    data->homeCellX = (uint16_t)self->position.components.x.parts.units >> 8;
    data->homeCellZ = (uint16_t)self->position.components.z.parts.units >> 8;
    UpdateMotionVectorState(self);
    MarkEntityCell(self->index, 2);
    display = self->parts[2].display;
    ENTITY_START_STATE(self, 1);
    self->parts[2].display = display & ~PART_HIDDEN;
}
