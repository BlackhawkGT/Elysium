#include "boss_master_tables.h"
#include "game_functions.h"
#include "handler_tables.h"
#include "sera.h"
#include "sera_second_form.h"
#include "state_tables.h"
#include "scalar_types.h"

void SeraSecondForm_Init(Actor *self, SeraSecondFormData *data);
void SeraSecondForm_Fight(Actor *self, SeraSecondFormData *data);
void SeraSecondForm_Defeated(Actor *self);
void SeraSecondForm_Variant3_DescendInScene(Actor *self, EventScene *scene);
void SeraSecondForm_Variant3_TalkInScene(Actor *self, EventScene *scene);
void ElysiumShuttle_Bob(Actor *self);
void ElysiumShuttle_BobUntilTold(Actor *self);
void ElysiumShuttle_StayTiltedUp(Actor *self);

/* 0x801010B8 */
Handler g_seraSecondFormStates[] = {
    SeraSecondForm_Init,
    SeraSecondForm_Fight,
    SeraSecondForm_Defeated,
};

/* 0x801011A0 */
ActorSceneFunc g_seraSecondFormVariant3States[] = {
    SeraSecondForm_Variant3_DescendInScene,
    SeraSecondForm_Variant3_TalkInScene,
    DoNothing,
};

/* 0x80103874 in DAT/ST1F01T.BIN */
ActorFunc g_elysiumShuttleKinds[] = {
    ElysiumShuttle_Bob,
    ElysiumShuttle_BobUntilTold,
    ElysiumShuttle_StayTiltedUp,
};

void SeraSecondForm_ChooseAttack(Actor *self, SeraSecondFormData *data);
void SeraSecondForm_FlyAcrossArena(Actor *self, SeraSecondFormData *data);
void SeraSecondForm_RetreatToEdge(Actor *self, SeraSecondFormData *data);
void SeraSecondForm_ChargeAtPlayer(Actor *self, SeraSecondFormData *data);
void SeraSecondForm_CircleWithAfterimages(Actor *self, SeraSecondFormData *data);
void SeraSecondForm_FireLaserRing(Actor *self, SeraSecondFormData *data);
void SeraSecondForm_FireChargedBeam(Actor *self, SeraSecondFormData *data);
void SeraSecondForm_SlamGround(Actor *self, SeraSecondFormData *data);
void SeraSecondForm_DropBombsOnPlayer(Actor *self, SeraSecondFormData *data);
void SeraSecondForm_SummonElectricBalls(Actor *self, SeraSecondFormData *data);

/* 0x801010C4 */
SeraSecondFormStateFunc g_seraSecondFormFightSteps[] = {
    SeraSecondForm_ChooseAttack,      SeraSecondForm_FlyAcrossArena,        SeraSecondForm_RetreatToEdge,
    SeraSecondForm_ChargeAtPlayer,    SeraSecondForm_CircleWithAfterimages, SeraSecondForm_CircleWithAfterimages,
    SeraSecondForm_FireLaserRing,     SeraSecondForm_FireChargedBeam,       SeraSecondForm_SlamGround,
    SeraSecondForm_DropBombsOnPlayer, SeraSecondForm_SummonElectricBalls,
};

/* 0x80101174 */
int16_t g_seraSecondFormScenePartFadeDelays[18] = {
    48, 32, 24, 16, 40, 32, 24, 128, 160, 256, 112, 104, 104, 96, 32, 32, 0, 0,
};

/* The tables a load of their file puts back */
const FileTable g_fileTables_entity_bosses_sera_second_form_data[] = {
    {"DAT/ST1F01T.BIN", (void *)&g_elysiumShuttleKinds, sizeof(g_elysiumShuttleKinds)},
    {"DAT/ST1F02T.BIN", (void *)&g_elysiumShuttleKinds, sizeof(g_elysiumShuttleKinds)},
    {"DAT/ST1FT.BIN", (void *)&g_elysiumShuttleKinds, sizeof(g_elysiumShuttleKinds)},
    {"DAT/ST52T.BIN", (void *)&g_elysiumShuttleKinds, sizeof(g_elysiumShuttleKinds)},
    {"DAT/ST5CT.BIN", (void *)&g_seraSecondFormFightSteps, sizeof(g_seraSecondFormFightSteps)},
    {"DAT/ST5CT.BIN", (void *)&g_seraSecondFormScenePartFadeDelays, sizeof(g_seraSecondFormScenePartFadeDelays)},
    {"DAT/ST5CT.BIN", (void *)&g_seraSecondFormStates, sizeof(g_seraSecondFormStates)},
    {"DAT/ST5CT.BIN", (void *)&g_seraSecondFormVariant3States, sizeof(g_seraSecondFormVariant3States)},
    {0},
};
