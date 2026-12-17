#ifndef MML2_TEISEL_SULPHUR_BOTTOM_H
#define MML2_TEISEL_SULPHUR_BOTTOM_H

#include "state_tables.h"
#include "face_animation.h"

extern ActorSceneFunc g_teiselSulphurBottomVariants[2];
extern FaceAnimation g_teiselSulphurBottomEyeAnimations[8];
extern FaceAnimation g_teiselSulphurBottomMouthAnimations[8];

void Teisel_SulphurBottom_RunVariant(Actor *self, EventScene *scene);

#endif
