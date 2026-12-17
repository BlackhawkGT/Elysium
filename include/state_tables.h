#ifndef MML2_STATE_TABLES_H
#define MML2_STATE_TABLES_H

#include "event_scene.h"
#include "scalar_types.h"
#include "entity.h"
#include "handler_tables.h"

typedef void (*ActorDataFunc)(Actor *self, void *data);
typedef void (*ActorFunc)(Actor *self);

struct Player;
typedef void (*PlayerStateFunc)(struct Player *);

typedef void (*SceneObjectFunc)(SceneObject *self);
typedef void (*SmallEntityFunc)(SmallEntity *self);
typedef void (*UnitFunc)(Unit *self);
typedef void (*ModelFunc)(Model *self);
typedef void (*EffectFunc)(Effect *self);

typedef void (*ActorDataSceneFunc)(Actor *self, void *data, EventScene *scene);
typedef void (*ModelDataSceneFunc)(Model *self, void *data, EventScene *scene);

typedef void (*ActorSceneFunc)(Actor *self, EventScene *scene);

typedef void (*EventSceneStepFunc)(EventScene *scene);

#endif
