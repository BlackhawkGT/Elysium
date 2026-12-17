#ifndef MML2_JAGD_KRABBE_SCENE_STATES_H
#define MML2_JAGD_KRABBE_SCENE_STATES_H
#include "entity.h"
#include "struct_copies.h"
#include "player.h"
#include "jagd_krabbe.h"
#include "event_scene.h"
typedef void (*JagdKrabbeSceneAction)(Actor *self, JagdKrabbeData *data, EventScene *scene);
extern JagdKrabbeSceneAction g_jagdKrabbeVariant1States[];
#endif
