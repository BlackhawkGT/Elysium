#include "entity_model_parts.h"
#include "entity_animation_functions.h"
#include "entity_allocators.h"
#include "entity_allocation_views.h"
#include "entity_pool_allocation_views.h"
#include "entity_lifetime_functions.h"
#include "game_globals.h"
#include "game_macros.h"

/* 0x8003EDE8 */
void *GetModelPartGroup(void *object, int ordinal)
{
    int remaining = (int32_t)((uint32_t)ordinal + 1);
    int index;
    for (index = 0; index < 32; ++index) {
        if (((Actor *)object)->partGroups & (1u << (31 - index))) {
            if ((remaining = (int32_t)((uint32_t)remaining - 1)) == 0)
                break;
        }
    }
    if (remaining)
        return 0;
    /* When the actor has no part groups and ordinal is -1, this returns the address just past the last group. */
    return g_modelPartGroups + index;
}

/* 0x8003EF94 */
int FindModelPartGroup(Actor *object, int packedIndex)
{
    int remaining = (packedIndex >> 2) + 1;
    int index = 0;
    for (; index < 32; ++index) {
        if (object->partGroups & (1u << (31 - index))) {
            if ((remaining = (int32_t)((uint32_t)remaining - 1)) == 0)
                break;
        }
    }
    if (remaining)
        return -1;
    return index;
}

/* 0x8003EE5C */
void *GetModelPartMatrix(void *object, int packedIndex)
{
    int slot = FindModelPartGroup(object, packedIndex);
    if (slot == -1)
        return 0;
    return (void *)((uintptr_t)&g_modelPartGroups[0].matrices[0] + (unsigned)slot * sizeof(ModelPartGroup) +
                    ((unsigned)packedIndex & 3u) * sizeof(EntityMatrix));
}

/* 0x8003EEC0 */
PartPosition *GetModelPartPosition(void *object, int packedIndex)
{
    uintptr_t address;
    int slot = FindModelPartGroup(object, packedIndex);
    if (slot == -1)
        return 0;
    address = (uintptr_t)&g_modelPartGroups[0].positions[0] + (unsigned)slot * sizeof(ModelPartGroup);
    return (PartPosition *)(address + ((unsigned)packedIndex & 3u) * sizeof(PartPosition));
}

/* 0x8003EDC4 */
void FreeModelPartGroups(void *object)
{
    /* A model is smaller than an actor, so for a model this reads a header word of the next model in memory. */
    g_usedModelPartGroups &= ~((Actor *)object)->partGroups;
}

/* 0x8003F200 */
void SetPrimaryMotionModeBits(Actor *object, unsigned a, unsigned b)
{
    object->transparency = (uint8_t)(((a & 1u) << 5) | ((b & 3u) << 1));
}

/* 0x8003F288 */
void SetSecondaryMotionModeBits(void *object, unsigned a, unsigned b)
{
    ((Model *)object)->transparency = (uint8_t)(((a & 1u) << 5) | ((b & 3u) << 1));
}

/* 0x8003F4B8 */
void SetPrimaryAnimationFrameAndUpdate(void *object, int animation, int frame)
{
    SetPrimaryAnimationFrame(object, animation, frame);
    UpdateAnimationRootTransform(object);
}

/* 0x8003F764 */
void StepPrimaryAnimation(void *object)
{
    AdvancePrimaryAnimationFrame(object);
    UpdateAnimationRootTransform(object);
}

/* 0x8003F21C */
void SetModelPartTransparency(Actor *object, int packedIndex, unsigned a, unsigned b)
{
    uintptr_t address;
    object->transparency = 1;
    address = (uintptr_t)GetModelPartGroup(object, packedIndex >> 2) + ((unsigned)packedIndex & 3u) * sizeof(uint32_t);
    *(uint8_t *)(address + sizeof(((ModelPartGroup *)0)->matrices) + sizeof(((ModelPartGroup *)0)->positions) + 3) =
        (uint8_t)(((a & 1u) << 5) | ((b & 3u) << 1));
}

/* 0x8003EF24 */
void SetModelPartScale(void *object, int packedIndex, const uint32_t *value)
{
    int slot = FindModelPartGroup(object, packedIndex);
    if (slot != -1) {
        unsigned index = (unsigned)packedIndex & 3u;
        uintptr_t address = (uintptr_t)&g_modelPartGroups[0].scales[0];
        unsigned offset = index * sizeof(uint32_t) + (unsigned)slot * sizeof(ModelPartGroup);
        *(uint32_t *)(address + offset) = *value;
    }
}

/* 0x8003E738 */
void *CreateStageObject(void)
{
    return CreateObject(8);
}

/* 0x8003E758 */
void *CreateCommonObject(void)
{
    return CreateObject(0);
}

/* 0x8003E7FC */
void *CreateStageModel(void)
{
    return CreateModel(8);
}

/* 0x8003E81C */
void *CreateCommonModel(void)
{
    return CreateModel(0);
}

/* 0x8003E8F4 */
void *CreateStageUnit(void)
{
    return CreateUnit(8);
}

/* 0x8003E914 */
void *CreateCommonUnit(void)
{
    return CreateUnit(0);
}

/* 0x8003E5AC */
void *CreateActor(void)
{
    uint32_t mask = g_actorLiveMask;
    int i;
    Actor *entity;
    ActorAllocationData *view;
    for (i = 0; i < 24; ++i) {
        if ((int32_t)(mask << i) >= 0) {
            g_actorLiveMask |= POOL_SLOT_BIT(i);
            entity = g_actors + i;
            view = (ActorAllocationData *)entity;
            ClearPlaceLeftBeforeWarp(entity); /* warp menu */
            entity->engineFlags = 3;
            entity->spawnFlags = 8;
            ENTITY_ALLOCATION_WORD(view, ActorAllocationData, typeWord) = 0;
            ENTITY_ALLOCATION_WORD(view, ActorAllocationData, stateWord) = 0;
            entity->spawn.owner = 0;
            ENTITY_ALLOCATION_WORD(view, ActorAllocationData, airborneWord) = 0;
            entity->groundEntity = 0;
            entity->extraCollisionShapes = 0;
            entity->extraCollisionShapeCount = 0;
            KeepStaleValues(entity); /* stale values */
            FIObjectCreated(entity); /* frame interpolation */
            return entity;
        }
    }
    return 0;
}

/* 0x8003E630 */
void *CreateMenuActor(void)
{
    uint32_t mask = g_actorLiveMask;
    int i;
    Actor *entity;
    ActorAllocationData *view;
    for (i = 24; i < 32; ++i) {
        if ((int32_t)(mask << i) >= 0) {
            g_actorLiveMask |= POOL_SLOT_BIT(i);
            entity = g_actors + i;
            view = (ActorAllocationData *)entity;
            ClearPlaceLeftBeforeWarp(entity); /* warp menu */
            entity->engineFlags = 3;
            entity->spawnFlags = 8;
            ENTITY_ALLOCATION_WORD(view, ActorAllocationData, typeWord) = 0;
            ENTITY_ALLOCATION_WORD(view, ActorAllocationData, stateWord) = 0;
            entity->spawn.owner = 0;
            ENTITY_ALLOCATION_WORD(view, ActorAllocationData, airborneWord) = 0;
            entity->groundEntity = 0;
            entity->extraCollisionShapes = 0;
            entity->extraCollisionShapeCount = 0;
            KeepStaleValues(entity); /* stale values */
            FIObjectCreated(entity); /* frame interpolation */
            return entity;
        }
    }
    return 0;
}

/* 0x8003E6B8 */
void *CreateEffect(void)
{
    uint32_t mask = g_effectLiveMask;
    int i;
    Effect *entity;
    EffectAllocationData *view;
    for (i = 0; i < 16; ++i) {
        if ((int32_t)(mask << i) >= 0) {
            g_effectLiveMask |= POOL_SLOT_BIT(i);
            entity = g_effects + i;
            view = (EffectAllocationData *)entity;
            ClearPlaceLeftBeforeWarp(entity); /* warp menu */
            entity->engineFlags = 3;
            entity->spawnFlags = 0;
            ENTITY_ALLOCATION_WORD(view, EffectAllocationData, typeWord) = 0;
            ENTITY_ALLOCATION_WORD(view, EffectAllocationData, stateWord) = 0;
            entity->spawn.owner = 0;
            ENTITY_ALLOCATION_WORD(view, EffectAllocationData, airborneWord) = 0;
            entity->groundEntity = 0;
            entity->extraCollisionShapes = 0;
            entity->extraCollisionShapeCount = 0;
            KeepStaleValues(entity); /* stale values */
            FIObjectCreated(entity); /* frame interpolation */
            return entity;
        }
    }
    return 0;
}

/* 0x8003E9D4 */
void *CreateSmallEntity(void)
{
    uint32_t mask = g_smallEntityLiveMask;
    int i;
    SmallEntity *entity;
    SmallEntityAllocationData *view;
    for (i = 0; i < 32; ++i) {
        if ((int32_t)(mask << i) >= 0) {
            g_smallEntityLiveMask |= POOL_SLOT_BIT(i);
            entity = g_smallEntities + i;
            view = (SmallEntityAllocationData *)entity;
            ClearPlaceLeftBeforeWarp(entity); /* warp menu */
            entity->engineFlags = 3;
            entity->spawnFlags = 8;
            ENTITY_ALLOCATION_WORD(view, SmallEntityAllocationData, typeWord) = 0;
            ENTITY_ALLOCATION_WORD(view, SmallEntityAllocationData, stateWord) = 0;
            entity->spawn.owner = 0;
            KeepStaleValues(entity); /* stale values */
            FIObjectCreated(entity); /* frame interpolation */
            return entity;
        }
    }
    return 0;
}

/* 0x8003E83C */
void *CreateModel(unsigned flag)
{
    int word, i;
    uint32_t bits;
    Model *model;
    ModelAllocationData *view;
    for (word = 0; word < 2; ++word) {
        bits = MODEL_LIVE_MASK_WORDS[word];
        for (i = 0; i < 32; ++i) {
            if ((int32_t)(bits << i) >= 0) {
                MODEL_LIVE_MASK_WORDS[word] |= POOL_SLOT_BIT(i);
                model = MODEL_POOL_ENTRIES + (word * 32 + i);
                view = (ModelAllocationData *)model;
                ClearPlaceLeftBeforeWarp(model); /* warp menu */
                model->engineFlags = 3;
                model->spawnFlags = (uint8_t)flag;
                ENTITY_ALLOCATION_WORD(view, ModelAllocationData, typeWord) = 0;
                ENTITY_ALLOCATION_WORD(view, ModelAllocationData, stateWord) = 0;
                model->spawn.owner = 0;
                ENTITY_ALLOCATION_WORD(view, ModelAllocationData, airborneWord) = 0;
                model->groundEntity = 0;
                model->extraCollisionShapes = 0;
                model->extraCollisionShapeCount = 0;
                KeepStaleValues(model); /* stale values */
                FIObjectCreated(model); /* frame interpolation */
                return model;
            }
        }
    }
    return 0;
}

/* 0x8003E934 */
void *CreateUnit(unsigned flag)
{
    int word, i;
    uint32_t bits;
    Unit *unit;
    UnitAllocationData *view;
    for (word = 0; word < 2; ++word) {
        bits = g_unitLiveMask[word];
        for (i = 0; i < 32; ++i) {
            if ((int32_t)(bits << i) >= 0) {
                g_unitLiveMask[word] |= POOL_SLOT_BIT(i);
                unit = UNIT_POOL_ENTRIES + (word * 32 + i);
                view = (UnitAllocationData *)unit;
                ClearPlaceLeftBeforeWarp(unit); /* warp menu */
                unit->engineFlags = 3;
                unit->spawnFlags = (uint8_t)flag;
                ENTITY_ALLOCATION_WORD(view, UnitAllocationData, typeWord) = 0;
                ENTITY_ALLOCATION_WORD(view, UnitAllocationData, stateWord) = 0;
                unit->spawn.owner = 0;
                KeepStaleValues(unit); /* stale values */
                FIObjectCreated(unit); /* frame interpolation */
                return unit;
            }
        }
    }
    return 0;
}

/* 0x8003E778 */
void *CreateObject(unsigned flag)
{
    uint32_t mask = g_objectLiveMask;
    int i;
    SceneObject *object;
    SceneObjectAllocationData *view;
    for (i = 0; i < 32; ++i) {
        if ((int32_t)(mask << i) >= 0) {
            g_objectLiveMask |= POOL_SLOT_BIT(i);
            object = SCENE_OBJECT_POOL + i;
            view = (SceneObjectAllocationData *)object;
            ClearPlaceLeftBeforeWarp(object); /* warp menu */
            object->engineFlags = 3;
            object->spawnFlags = (uint8_t)flag;
            ENTITY_ALLOCATION_WORD(view, SceneObjectAllocationData, typeWord) = 0;
            ENTITY_ALLOCATION_WORD(view, SceneObjectAllocationData, stateWord) = 0;
            object->spawn.owner = 0;
            ENTITY_ALLOCATION_WORD(view, SceneObjectAllocationData, airborneWord) = 0;
            object->groundEntity = 0;
            object->extraCollisionShapes = 0;
            object->extraCollisionShapeCount = 0;
            KeepStaleValues(object); /* stale values */
            FIObjectCreated(object); /* frame interpolation */
            return object;
        }
    }
    return 0;
}
