#include "game_functions.h"
#include "state_tables.h"

void Sera_SulphurBottom_ApplyMotionCues(Actor *self, EventScene *scene);

/* 0x800F978C */
ActorSceneFunc g_seraSulphurBottomVariants[] = {
    Sera_SulphurBottom_ApplyMotionCues,
    DoNothing,
};
