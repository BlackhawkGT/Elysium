#include "game_functions.h"
#include "stage27_actor_motion.h"
#include "state_tables.h"

/* 0x8010095C */
ActorSceneFunc g_barrellVariants[] = {
    Barrell_SaulKadaRuinsB_UpdateMotion,
    Barrell_SaulKadaRuinsB_UpdateMovement,
    DoNothing,
    Barrell_SaulKadaRuinsB_UpdateEntrance,
};
