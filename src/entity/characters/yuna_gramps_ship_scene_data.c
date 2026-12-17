#include "state_tables.h"
#include "yuna_gramps_ship.h"

void Yuna_GrampsShipScene_PlayCue6Motion(Actor *self, EventScene *scene);
void Yuna_GrampsShipScene_HoldPoseUntilCue2(Actor *self, EventScene *scene);
void Yuna_GrampsShipScene_HoldPose(Actor *self, struct EventScene *context);
void Yuna_GrampsShipScene_ChangeFaceAtTime21(Actor *self, EventScene *scene);
void Yuna_GrampsShipScene_PlayCuedMotion(Actor *self, EventScene *scene);

/* 0x800F550C */
ActorSceneFunc g_yunaGrampsShipSceneVariants[] = {
    Yuna_GrampsShipScene_PlayCue6Motion,     Yuna_GrampsShipScene_HoldPoseUntilCue2, Yuna_GrampsShipScene_HoldPose,
    Yuna_GrampsShipScene_ChangeFaceAtTime21, Yuna_GrampsShipScene_PlayCuedMotion,
};
