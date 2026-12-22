#include "background_layers.h"
#include "collision_links.h"
#include "entity_lifetime_functions.h"
#include "entity_pool_control.h"
#include "entity_pool_updates.h"
#include "entity_position_shift.h"
#include "game_functions.h"
#include "game_globals.h"

#define ACTIVE(mask, index) ((int32_t)((mask) << (index)) < 0)

/* 0x8003DAB0 */
void SetEntityPoolFlags(void *object, unsigned flags)
{
    EntityHeader *record = object;
    if (flags & 1)
        record->engineFlags ^= ENGINE_UPDATE;
    if (flags & 4)
        record->engineFlags ^= ENGINE_DRAW;
    if (flags & 2)
        record->engineFlags |= ENGINE_UPDATE;
    if (flags & 8)
        record->engineFlags |= ENGINE_DRAW;
}

/* 0x8003DB28 */
void RemoveEntitiesAndShiftRest(unsigned flags, const ShortVector *offset)
{
    Actor *actor;
    Effect *effect;
    SceneObject *object;
    Model *model;
    Unit *unit;
    SmallEntity *small;
    uint32_t mask;
    unsigned subtype;
    int i, nestedIndex;
    if (flags & 6) {
        actor = g_actors;
        mask = g_actorLiveMask;
        for (i = 0; i < 24; ++i, ++actor) {
            if (ACTIVE(mask, i)) {
                subtype = actor->spawnFlags & 3;
                if (((flags & 2) && subtype == 0) || ((flags & 4) && subtype == 2)) {
                    if (actor->engineFlags & ENGINE_KEEP_ON_AREA_CHANGE) {
                        if (offset)
                            TranslateEntityXZ(actor, offset);
                    } else
                        RemoveActor(actor);
                }
            }
        }
    }
    if (flags & 8) {
        effect = g_effects;
        mask = g_effectLiveMask;
        for (i = 0; i < 16; ++i, ++effect)
            if (ACTIVE(mask, i)) {
                if (effect->engineFlags & ENGINE_KEEP_ON_AREA_CHANGE) {
                    if (offset)
                        TranslateEntityXZ(effect, offset);
                } else
                    RemoveEffect(effect);
            }
    }
    if (flags & 0x10) {
        object = g_objects;
        mask = g_objectLiveMask;
        for (i = 0; i < 32; ++i, ++object)
            if (ACTIVE(mask, i)) {
                if (object->engineFlags & ENGINE_KEEP_ON_AREA_CHANGE) {
                    if (offset)
                        TranslateEntityXZ(object, offset);
                } else
                    RemoveObject(object);
            }
    }
    if (flags & 0xE0) {
        model = g_models;
        for (i = 0; i < 2; ++i) {
            mask = g_modelLiveMasks[i];
            for (nestedIndex = 0; nestedIndex < 32; ++nestedIndex, ++model) {
                if (ACTIVE(mask, nestedIndex)) {
                    subtype = model->spawnFlags & 3;
                    /* The subtype tests are loose; one true term is enough. */
                    if (!(flags & 0x20) || subtype == 0 || !(flags & 0x40) || subtype == 1 || !(flags & 0x80) ||
                        subtype == 2) {
                        if (model->engineFlags & ENGINE_KEEP_ON_AREA_CHANGE) {
                            if (offset)
                                TranslateEntityXZ(model, offset);
                        } else
                            RemoveModel(model);
                    }
                }
            }
        }
    }
    if (flags & 0x700) {
        unit = g_units;
        for (i = 0; i < 2; ++i) {
            mask = g_unitLiveMask[i];
            for (nestedIndex = 0; nestedIndex < 32; ++nestedIndex, ++unit) {
                if (ACTIVE(mask, nestedIndex)) {
                    subtype = unit->spawnFlags & 3;
                    if (!(flags & 0x100) || subtype == 0 || !(flags & 0x200) || subtype == 1 || !(flags & 0x400) ||
                        subtype == 2) {
                        if (unit->engineFlags & ENGINE_KEEP_ON_AREA_CHANGE) {
                            if (offset)
                                TranslateShortPositionXZ(unit, offset);
                        } else
                            RemoveUnit(unit);
                    }
                }
            }
        }
    }
    if (flags & 0x800) {
        small = g_smallEntities;
        mask = g_smallEntityLiveMask;
        for (i = 0; i < 32; ++i, ++small)
            if (ACTIVE(mask, i)) {
                if (small->engineFlags & ENGINE_KEEP_ON_AREA_CHANGE) {
                    if (offset)
                        TranslateShortPositionXZ(small, offset);
                } else
                    RemoveSmallEntity(small);
            }
    }
}

/* 0x8003D654 */
void ControlEntityPools(unsigned selection, unsigned operation)
{
    Player *player;
    Actor *actor;
    Effect *effect;
    SceneObject *object;
    Model *model;
    Unit *unit;
    SmallEntity *small;
    BackgroundLayer *layer;
    uint32_t mask;
    unsigned subtype;
    int i, nestedIndex;
    if (selection & 1) {
        player = &g_player;
        if (operation & 0x80)
            player->flags = 0;
        else
            SetEntityPoolFlags(player, operation);
    }
    if (selection & 6) {
        actor = g_actors;
        mask = g_actorLiveMask;
        for (i = 0; i < 24; ++i, ++actor) {
            if (ACTIVE(mask, i)) {
                subtype = actor->spawnFlags & 3;
                if (((selection & 2) && subtype == 0) || ((selection & 4) && subtype == 2)) {
                    if (operation & 0x80) {
                        ClearCollisionLinksForOwner(actor);
                        RemoveActor(actor);
                    } else
                        SetEntityPoolFlags(actor, operation);
                }
            }
        }
    }
    if (selection & 8) {
        effect = g_effects;
        mask = g_effectLiveMask;
        for (i = 0; i < 16; ++i, ++effect)
            if (ACTIVE(mask, i)) {
                if (operation & 0x80) {
                    ClearCollisionLinksForOwner(effect);
                    RemoveEffect(effect);
                } else
                    SetEntityPoolFlags(effect, operation);
            }
    }
    if (selection & 0x10) {
        object = g_objects;
        mask = g_objectLiveMask;
        for (i = 0; i < 32; ++i, ++object)
            if (ACTIVE(mask, i)) {
                if (operation & 0x80) {
                    ClearCollisionLinksForOwner(object);
                    RemoveObject(object);
                } else
                    SetEntityPoolFlags(object, operation);
            }
    }
    if (selection & 0xE0) {
        model = g_models;
        for (i = 0; i < 2; ++i) {
            mask = g_modelLiveMasks[i];
            for (nestedIndex = 0; nestedIndex < 32; ++nestedIndex, ++model) {
                if (ACTIVE(mask, nestedIndex)) {
                    subtype = model->spawnFlags & 3;
                    if (((selection & 0x20) && subtype == 0) || ((selection & 0x40) && subtype == 1) ||
                        ((selection & 0x80) && subtype == 2)) {
                        if (operation & 0x80) {
                            ClearCollisionLinksForOwner(model);
                            RemoveModel(model);
                        } else
                            SetEntityPoolFlags(model, operation);
                    }
                }
            }
        }
    }
    if (selection & 0x700) {
        unit = g_units;
        for (i = 0; i < 2; ++i) {
            mask = g_unitLiveMask[i];
            for (nestedIndex = 0; nestedIndex < 32; ++nestedIndex, ++unit) {
                if (ACTIVE(mask, nestedIndex)) {
                    subtype = unit->spawnFlags & 3;
                    if (((selection & 0x100) && subtype == 0) || ((selection & 0x200) && subtype == 1) ||
                        ((selection & 0x400) && subtype == 2)) {
                        if (operation & 0x80)
                            RemoveUnit(unit);
                        else
                            SetEntityPoolFlags(unit, operation);
                    }
                }
            }
        }
    }
    if (selection & 0x800) {
        small = g_smallEntities;
        mask = g_smallEntityLiveMask;
        for (i = 0; i < 32; ++i, ++small)
            if (ACTIVE(mask, i)) {
                if (operation & 0x80)
                    RemoveSmallEntity(small);
                else
                    SetEntityPoolFlags(small, operation);
            }
    }
    if (selection & 0x1000) {
        layer = g_backgroundLayers;
        for (i = 0; i < BACKGROUND_LAYER_COUNT; ++i, ++layer) {
            if (layer->flags & 3) {
                if (operation & 0x80)
                    layer->flags = 0;
                else {
                    if (operation & 1)
                        layer->flags ^= 1;
                    if (operation & 4)
                        layer->flags ^= 2;
                    if (operation & 2)
                        layer->flags |= 1;
                    if (operation & 8)
                        layer->flags |= 2;
                }
            }
        }
    }
}

/* 0x8003C890 */
void UpdateActors(void)
{
    for (g_currentActor = g_actors; g_currentActor < g_actors + 24; ++g_currentActor) {
        if (((signed char)g_currentActor->flags & g_currentActor->engineFlags & ENGINE_UPDATE) != 0) {
            FI_OBJECT_TURN(g_currentActor, TURN_PLACE_FIXED, g_actorTypes[g_currentActor->type][g_currentActor->subtype](g_currentActor)); /* frame interpolation */
        }
    }
}

/* 0x8003D00C */
void UpdateSmallEntities(void)
{
    for (g_currentSmallEntity = g_smallEntities; g_currentSmallEntity < g_smallEntities + 32; ++g_currentSmallEntity) {
        if ((((signed char)g_currentSmallEntity->flags & g_currentSmallEntity->engineFlags & ENGINE_UPDATE) != 0) &&
            (g_currentSmallEntity->type != 0) && ((g_currentSmallEntity->spawnFlags & 4) == 0)) {
            FI_OBJECT_TURN(g_currentSmallEntity, TURN_PLACE_WHOLE, g_smallTypes[g_currentSmallEntity->type](g_currentSmallEntity)); /* frame interpolation */
        }
    }
}

/* 0x8003D0E4 */
void UpdateLateSmallEntities(void)
{
    for (g_currentSmallEntity = g_smallEntities; g_currentSmallEntity < g_smallEntities + 32; ++g_currentSmallEntity) {
        if ((((signed char)g_currentSmallEntity->flags & g_currentSmallEntity->engineFlags & ENGINE_UPDATE) != 0) &&
            ((g_currentSmallEntity->spawnFlags & 4) != 0)) {
            if (g_currentSmallEntity->type != 0) {
                FI_OBJECT_TURN(g_currentSmallEntity, TURN_PLACE_WHOLE, g_smallTypes[g_currentSmallEntity->type](g_currentSmallEntity)); /* frame interpolation */
            } else if ((signed char)g_currentSmallEntity->spawn.owner->flags != 0) {
                g_currentSmallEntity->flags = 1;
            } else {
                RemoveSmallEntity(g_currentSmallEntity);
            }
        }
    }
}

/* 0x8003CACC */
void UpdateObjects(void)
{
    for (g_currentObject = g_objects; g_currentObject < g_objects + 32; ++g_currentObject) {
        if (((signed char)g_currentObject->flags & g_currentObject->engineFlags & ENGINE_UPDATE) != 0) {
            BeginFIObjectTurn(g_currentObject, TURN_PLACE_FIXED); /* frame interpolation */
            if ((g_currentObject->spawnFlags & 8) != 0) {
                ((StageObjectFunc *)g_objectTypes)[g_currentObject->type](g_currentObject);
            } else {
                g_effectTypes[g_currentObject->type]((Effect *)g_currentObject);
            }
            EndFIObjectTurn(); /* frame interpolation */
        }
    }
}

/* 0x8003CCE4 */
void UpdateLateModels(void)
{
    unsigned int flags;
    for (g_currentModel = g_models; g_currentModel < &g_models[64]; ++g_currentModel) {
        if ((((signed char)g_currentModel->flags & g_currentModel->engineFlags & ENGINE_UPDATE) != 0) &&
            (((flags = g_currentModel->spawnFlags) & 4) != 0)) {
            BeginFIObjectTurn(g_currentModel, TURN_PLACE_FIXED); /* frame interpolation */
            if ((flags & 8) != 0) {
                ((StageModelFunc **)g_modelTypes)[g_currentModel->type][g_currentModel->subtype](g_currentModel);
            } else {
                g_commonModelTypes[g_currentModel->type](g_currentModel);
            }
            EndFIObjectTurn(); /* frame interpolation */
        }
    }
}

/* 0x8003CDFC */
void UpdateUnits(void)
{
    unsigned int unitFlags;
    for (g_currentUnit = g_units; g_currentUnit < g_units + 64; ++g_currentUnit) {
        if ((((signed char)g_currentUnit->flags & g_currentUnit->engineFlags & ENGINE_UPDATE) != 0) &&
            (((unitFlags = g_currentUnit->spawnFlags) & 4) == 0)) {
            BeginFIObjectTurn(g_currentUnit, TURN_PLACE_WHOLE); /* frame interpolation */
            if ((unitFlags & 8) != 0) {
                ((StageUnitFunc *)g_unitTypes)[g_currentUnit->type](g_currentUnit);
            } else {
                g_commonUnitTypes[g_currentUnit->type](g_currentUnit);
            }
            EndFIObjectTurn(); /* frame interpolation */
        }
    }
}

/* 0x8003CF04 */
void UpdateLateUnits(void)
{
    unsigned int unitFlags;
    for (g_currentUnit = g_units; g_currentUnit < g_units + 64; ++g_currentUnit) {
        if ((((signed char)g_currentUnit->flags & g_currentUnit->engineFlags & ENGINE_UPDATE) != 0) &&
            (((unitFlags = g_currentUnit->spawnFlags) & 4) != 0)) {
            BeginFIObjectTurn(g_currentUnit, TURN_PLACE_WHOLE); /* frame interpolation */
            if ((unitFlags & 8) != 0) {
                ((StageUnitFunc *)g_unitTypes)[g_currentUnit->type](g_currentUnit);
            } else {
                g_commonUnitTypes[g_currentUnit->type](g_currentUnit);
            }
            EndFIObjectTurn(); /* frame interpolation */
        }
    }
}

/* 0x8003CBCC */
void UpdateModels(void)
{
    unsigned int flags;
    for (g_currentModel = g_models; g_currentModel < &g_models[64]; ++g_currentModel) {
        if ((((signed char)g_currentModel->flags & g_currentModel->engineFlags & ENGINE_UPDATE) != 0) &&
            (((flags = g_currentModel->spawnFlags) & 4) == 0)) {
            BeginFIObjectTurn(g_currentModel, TURN_PLACE_FIXED); /* frame interpolation */
            if ((flags & 8) != 0) {
                ((StageModelFunc **)g_modelTypes)[g_currentModel->type][g_currentModel->subtype](g_currentModel);
            } else {
                g_commonModelTypes[g_currentModel->type](g_currentModel);
            }
            EndFIObjectTurn(); /* frame interpolation */
        }
    }
}

/* 0x8003C950 */
void UpdateMenuActors(void)
{
    for (g_currentActor = g_actors + 24; g_currentActor < g_actors + 32; ++g_currentActor) {
        if (((signed char)g_currentActor->flags & g_currentActor->engineFlags & ENGINE_UPDATE) != 0) {
            g_actorTypes[g_currentActor->type][g_currentActor->subtype](g_currentActor);
        }
    }
}

/* 0x8003CA10 */
void UpdateEffects(void)
{
    for (g_currentEffect = g_effects; g_currentEffect < g_effects + 16; ++g_currentEffect) {
        if (((signed char)g_currentEffect->flags & g_currentEffect->engineFlags & ENGINE_UPDATE) != 0) {
            FI_OBJECT_TURN(g_currentEffect, TURN_PLACE_FIXED, g_effectTypes[g_currentEffect->type](g_currentEffect)); /* frame interpolation */
        }
    }
}
