#ifndef MML2_NINO_ZIMMERMAN_SCENE_H
#define MML2_NINO_ZIMMERMAN_SCENE_H

#include "event_timeline.h"
#include "event_scene.h"
#include "player_struct.h"
#include "scene_script.h"

typedef struct Nino33SceneData {
    Actor *actor;
    int16_t returnX;
    int16_t returnZ;
} Nino33SceneData;

typedef union Nino33SceneDataLayout {
    EventScene scene;
    struct {
        uint8_t header[12];
        Nino33SceneData data;
    } layout;
} Nino33SceneDataLayout;

#define NINO33_SCENE_DATA(scene) (&((Nino33SceneDataLayout *)(scene))->layout.data)

extern SceneWord g_ninoEvent33CameraScript[3];
extern EventStep g_ninoEvent33Timeline[2];

void LaunchPlayerUpward(Player *player, int straightUp);
void NinoEvent33_BouncePlayerUp(EventScene *scene);

#endif
