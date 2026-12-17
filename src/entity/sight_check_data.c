#include "collision_shape.h"
#include "entity_sight_check_views.h"
#include "state_tables.h"
#include "struct_copies.h"

/* 0x800F4A38 in DAT/ST08T.BIN */
CollisionShape g_sightCheckBounds = { 0, 0, 0, 0, 0, 0 };

/* 0x800F4A44 in DAT/ST08T.BIN */
SightCheckTarget g_sightTarget = { { 0, 0, 0, 0 } };

/* 0x800F4A4C in DAT/ST08T.BIN */
LongVector g_sightCheckStep = { 0, 0, 0, 0 };

/* The tables a load of their file puts back */
const FileTable g_fileTables_entity_sight_check_data[] = {
    {"DAT/ST08T.BIN", (void *)&g_sightCheckBounds, sizeof(g_sightCheckBounds)},
    {"DAT/ST08T.BIN", (void *)&g_sightCheckStep, sizeof(g_sightCheckStep)},
    {"DAT/ST08T.BIN", (void *)&g_sightTarget, sizeof(g_sightTarget)},
    {"DAT/ST09T.BIN", (void *)&g_sightCheckBounds, sizeof(g_sightCheckBounds)},
    {"DAT/ST09T.BIN", (void *)&g_sightCheckStep, sizeof(g_sightCheckStep)},
    {"DAT/ST09T.BIN", (void *)&g_sightTarget, sizeof(g_sightTarget)},
    {"DAT/ST0DT.BIN", (void *)&g_sightCheckBounds, sizeof(g_sightCheckBounds)},
    {"DAT/ST0DT.BIN", (void *)&g_sightCheckStep, sizeof(g_sightCheckStep)},
    {"DAT/ST0DT.BIN", (void *)&g_sightTarget, sizeof(g_sightTarget)},
    {"DAT/ST0FT.BIN", (void *)&g_sightCheckBounds, sizeof(g_sightCheckBounds)},
    {"DAT/ST0FT.BIN", (void *)&g_sightCheckStep, sizeof(g_sightCheckStep)},
    {"DAT/ST0FT.BIN", (void *)&g_sightTarget, sizeof(g_sightTarget)},
    {"DAT/ST12T.BIN", (void *)&g_sightCheckBounds, sizeof(g_sightCheckBounds)},
    {"DAT/ST12T.BIN", (void *)&g_sightCheckStep, sizeof(g_sightCheckStep)},
    {"DAT/ST12T.BIN", (void *)&g_sightTarget, sizeof(g_sightTarget)},
    {"DAT/ST13T.BIN", (void *)&g_sightCheckBounds, sizeof(g_sightCheckBounds)},
    {"DAT/ST13T.BIN", (void *)&g_sightCheckStep, sizeof(g_sightCheckStep)},
    {"DAT/ST13T.BIN", (void *)&g_sightTarget, sizeof(g_sightTarget)},
    {"DAT/ST14T.BIN", (void *)&g_sightCheckBounds, sizeof(g_sightCheckBounds)},
    {"DAT/ST14T.BIN", (void *)&g_sightCheckStep, sizeof(g_sightCheckStep)},
    {"DAT/ST14T.BIN", (void *)&g_sightTarget, sizeof(g_sightTarget)},
    {"DAT/ST1D01T.BIN", (void *)&g_sightCheckBounds, sizeof(g_sightCheckBounds)},
    {"DAT/ST1D01T.BIN", (void *)&g_sightCheckStep, sizeof(g_sightCheckStep)},
    {"DAT/ST1D01T.BIN", (void *)&g_sightTarget, sizeof(g_sightTarget)},
    {"DAT/ST1DT.BIN", (void *)&g_sightCheckBounds, sizeof(g_sightCheckBounds)},
    {"DAT/ST1DT.BIN", (void *)&g_sightCheckStep, sizeof(g_sightCheckStep)},
    {"DAT/ST1DT.BIN", (void *)&g_sightTarget, sizeof(g_sightTarget)},
    {"DAT/ST26T.BIN", (void *)&g_sightCheckBounds, sizeof(g_sightCheckBounds)},
    {"DAT/ST26T.BIN", (void *)&g_sightCheckStep, sizeof(g_sightCheckStep)},
    {"DAT/ST26T.BIN", (void *)&g_sightTarget, sizeof(g_sightTarget)},
    {"DAT/ST28T.BIN", (void *)&g_sightCheckBounds, sizeof(g_sightCheckBounds)},
    {"DAT/ST28T.BIN", (void *)&g_sightCheckStep, sizeof(g_sightCheckStep)},
    {"DAT/ST28T.BIN", (void *)&g_sightTarget, sizeof(g_sightTarget)},
    {"DAT/ST2DT.BIN", (void *)&g_sightCheckBounds, sizeof(g_sightCheckBounds)},
    {"DAT/ST2DT.BIN", (void *)&g_sightCheckStep, sizeof(g_sightCheckStep)},
    {"DAT/ST2DT.BIN", (void *)&g_sightTarget, sizeof(g_sightTarget)},
    {"DAT/ST34T.BIN", (void *)&g_sightCheckBounds, sizeof(g_sightCheckBounds)},
    {"DAT/ST34T.BIN", (void *)&g_sightCheckStep, sizeof(g_sightCheckStep)},
    {"DAT/ST34T.BIN", (void *)&g_sightTarget, sizeof(g_sightTarget)},
    {"DAT/ST36T.BIN", (void *)&g_sightCheckBounds, sizeof(g_sightCheckBounds)},
    {"DAT/ST36T.BIN", (void *)&g_sightCheckStep, sizeof(g_sightCheckStep)},
    {"DAT/ST36T.BIN", (void *)&g_sightTarget, sizeof(g_sightTarget)},
    {"DAT/ST38T.BIN", (void *)&g_sightCheckBounds, sizeof(g_sightCheckBounds)},
    {"DAT/ST38T.BIN", (void *)&g_sightCheckStep, sizeof(g_sightCheckStep)},
    {"DAT/ST38T.BIN", (void *)&g_sightTarget, sizeof(g_sightTarget)},
    {"DAT/ST4DT.BIN", (void *)&g_sightCheckBounds, sizeof(g_sightCheckBounds)},
    {"DAT/ST4DT.BIN", (void *)&g_sightCheckStep, sizeof(g_sightCheckStep)},
    {"DAT/ST4DT.BIN", (void *)&g_sightTarget, sizeof(g_sightTarget)},
    {"DAT/ST4ET.BIN", (void *)&g_sightCheckBounds, sizeof(g_sightCheckBounds)},
    {"DAT/ST4ET.BIN", (void *)&g_sightCheckStep, sizeof(g_sightCheckStep)},
    {"DAT/ST4ET.BIN", (void *)&g_sightTarget, sizeof(g_sightTarget)},
    {"DAT/ST50T.BIN", (void *)&g_sightCheckBounds, sizeof(g_sightCheckBounds)},
    {"DAT/ST50T.BIN", (void *)&g_sightCheckStep, sizeof(g_sightCheckStep)},
    {"DAT/ST50T.BIN", (void *)&g_sightTarget, sizeof(g_sightTarget)},
    {"DAT/ST51T.BIN", (void *)&g_sightCheckBounds, sizeof(g_sightCheckBounds)},
    {"DAT/ST51T.BIN", (void *)&g_sightCheckStep, sizeof(g_sightCheckStep)},
    {"DAT/ST51T.BIN", (void *)&g_sightTarget, sizeof(g_sightTarget)},
    {"DAT/ST55T.BIN", (void *)&g_sightCheckBounds, sizeof(g_sightCheckBounds)},
    {"DAT/ST55T.BIN", (void *)&g_sightCheckStep, sizeof(g_sightCheckStep)},
    {"DAT/ST55T.BIN", (void *)&g_sightTarget, sizeof(g_sightTarget)},
    {0},
};
