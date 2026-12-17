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

/* The tables a load of their file puts back */
const FileTable g_fileTables_entity_characters_barrell_4_data[] = {
    {"DAT/ST27T.BIN", (void *)&g_barrellVariants, sizeof(g_barrellVariants)},
    {0},
};
