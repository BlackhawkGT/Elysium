#include "angles.h"
#include "animation_pose_build.h"
#include "callbacks.h"
#include "callbacks_entity.h"
#include "drache_ships.h"
#include "effect_functions.h"
#include "entity.h"
#include "entity_views.h"
#include "fixed_point.h"
#include "flag_names.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "hit_record.h"
#include "map_piece.h"
#include "object_functions.h"
#include "player_position_words.h"
#include "random.h"
#include "scalar_types.h"
#include "scene_data.h"
#include "sera.h"
#include "stage_data.h"
#include "world_functions.h"
#include "thrown_goods_spin_work.h"
#include "entity_allocators.h"

/* 0x800F8320 */
void SetBlitzkriegThrownGoodsHitSphere(Model *self)
{
    HitRecord *hitResult = g_thrownGoodsData;
    hitResult->x = self->previousPosition.x.parts.units;
    hitResult->z = self->previousPosition.z.parts.units;
    hitResult->flags = 0;
    g_workPoint.parts.x = self->position.components.x.parts.units;
    g_workPoint.parts.y = self->position.components.y.parts.units;
    g_workPoint.parts.z = self->position.components.z.parts.units;
    AddHitSphere(&g_workPoint.parts.x, hitResult,
                 ((unsigned)self->index << 24) | (HIT_CLASS_ENEMY_ATTACK | HIT_NO_LOCK_ON | 8),
                 self->spawn.settings.spawnSetting | 0xff900000);
}

/* 0x800F7ED0 */
void BlitzkriegThrownGoods_Init(Model *self)
{
    int attached;
    uint32_t random;
    uint16_t pitch;
    attached = AttachEntityModelVariant(self, &self->variant);
    if (attached == 0) {
        RemoveModel(self);
        return;
    }
    self->airborne = 1;
    self->onEntity = 0;
    self->groundEntity = 0;
    self->collisionShape = &g_thrownGoodsCollisionShape;
    self->extraCollisionShapeCount = 0;
    self->flags |= ENTITY_VISIBLE;
    self->entityCollision = 0;
    self->extraCollisionShapes = 0;
    random = NEXT_RANDOM_SEED2(g_randomSeed);
    pitch = random & ANGLE_MASK;
    g_randomSeed = random;
    self->pitchSpeed = pitch;
    self->turnSpeed = (random >> 12) & ANGLE_MASK;
    ZeroWordRange(&self->data, &self->data.words[3]);
    ENTITY_START_STATE(self, 1);
}

/* 0x800F8254 */
void BlitzkriegThrownGoods_SpinAndDrawRing(Model *self)
{
    ((ThrownGoodsSpinWork *)&self->velocity)->phase += 291;
    DrawHorizontalRing(self);
}

/* 0x800F8154 */
void BlitzkriegThrownGoods_PuffAndRemove(Model *self)
{
    Unit *puff;
    uint32_t seed;
    puff = CreateCommonUnit();
    if (puff != 0) {
        puff->flags = 1;
        puff->type = 0;
        puff->spawnFlags |= 5;
        puff->variant = 3;
        puff->position.x = self->position.components.x.parts.units;
        puff->position.y = self->position.components.y.parts.units;
        puff->position.z = self->position.components.z.parts.units;
        seed = NEXT_RANDOM2();
        puff->spawn.values.spawnValue = (seed & 0x1f) + 32;
    }
    RemoveModel(self);
}

/* 0x800F8280 */
void BlitzkriegThrownGoods_RingPuffAndRemove(Model *self)
{
    Unit *puff;
    uint32_t seed;
    puff = CreateCommonUnit();
    if (puff != 0) {
        puff->flags = 1;
        puff->type = 0;
        puff->spawnFlags |= 5;
        puff->variant = 3;
        puff->position.x = self->position.components.x.parts.units;
        puff->position.y = self->position.components.y.parts.units;
        puff->position.z = self->position.components.z.parts.units;
        seed = NEXT_RANDOM2();
        puff->spawn.values.spawnValue = (seed & 0x1f) + 32;
    }
    RemoveModel(self);
}

extern ModelFunc *g_blitzkriegThrownGoodsStates[];

/* 0x800F7E38 */
void UpdateBlitzkriegThrownGoods(Model *self)
{
    self->previousPosition = self->position.coordinates;
    SAVE_PREVIOUS_FACING(self);
    self->wasAirborne = self->airborne;
    g_thrownGoodsData = (HitRecord *)&self->data;
    g_blitzkriegThrownGoodsStates[self->subtype][self->state](self);
}
