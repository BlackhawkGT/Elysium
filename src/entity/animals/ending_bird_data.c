#include "ending_bird.h"
#include "entity_helpers.h"
#include "state_tables.h"
#include "entity.h"
#include "face_animation.h"
#include "game_functions.h"
#include "game_globals.h"
#include "golbesh_controllers.h"
#include "golbesh_steps.h"
#include "model_variant_data.h"
#include "collision_shape.h"
#include "scalar_types.h"

void EndingBird_Init(Actor *self);
void EndingBird_RunStep(Actor *self);

/* 0x800F2154 */
ActorFunc g_endingBirdStates[] = {
    EndingBird_Init,
    EndingBird_RunStep,
    RemoveActorState,
};

void EndingBird_FlyInArc(Actor *self);

/* 0x800F2160 in DAT/ST54T.BIN */
ActorFunc g_endingBirdSteps[] = {
    EndingBird_FlyInArc,
};

/* 0x800F213C */
CollisionShape g_endingBirdCollisionShape = { 0, 0, 0, 0, 0, 0 };

/* 0x800F2148 */
CollisionCylinder g_endingBirdExtraCollisionShapes[1] = {
    { 0, 0, 0, 0, 0, 0 },
};
