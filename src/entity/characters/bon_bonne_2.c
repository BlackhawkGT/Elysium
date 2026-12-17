#include "game_globals.h"

extern ActorSceneFunc g_bonBonneVariantScenes[];

/* 0x800EDE18 */
void BonBonne_RunVariantScene(Actor *self, EventScene *scene)
{
    g_bonBonneVariantScenes[self->variant](self, &g_eventScene);
}
