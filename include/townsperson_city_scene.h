#ifndef MML2_TOWNSPERSON_CITY_SCENE_H
#define MML2_TOWNSPERSON_CITY_SCENE_H

#include "state_tables.h"

typedef struct TownspersonSceneWalkerData {
    uint8_t animationFlags;
    uint8_t animationFrame;
    uint8_t _02[0x1E];
} TownspersonSceneWalkerData;

#define TOWNSPERSON_SCENE_WALKER_DATA(e) ((TownspersonSceneWalkerData *)&(e)->data)

extern ActorSceneFunc g_townspersonYosyonkeCityScripts[1];

extern ActorSceneFunc g_kitoCutsceneWalkVariant11Script[1];
extern ActorSceneFunc g_kitoCutsceneWalkVariant12Script[1];

void Townsperson_KitoCutsceneWalkVariant11(Actor *self, EventScene *scene);

#endif
