#include "collision_shape.h"
#include "entity_helpers.h"
#include "machine_functions.h"
#include "machine_master_callbacks.h"
#include "state_tables.h"
#include "zimmerman_glyde_gun.h"

void PokteQuizTrio_Init(Actor *self, PokteQuizTrioData *data);
void PokteQuizTrio_RunStateAndTurn(Actor *self, PokteQuizTrioData *data);
void PokteQuizTrio_TalkWhenExamined(Actor *self, PokteQuizTrioData *data);
void PokteQuizTrio_TalkToPlayer(Actor *self, PokteQuizTrioData *data);

/* 0x800EB090 */
CollisionShape g_pokteQuizTrioCollisionShape = { -32, 32, -160, 0, -32, 32 };

/* 0x800EB09C */
CollisionCylinder g_pokteQuizTrioExtraCollisionShape[1] = {
    { 0, 0, 0, 48, -64, 64 },
};

/* 0x800EB0A8 */
Handler g_pokteQuizTrioMayorsHomeStates[3] = {
    PokteQuizTrio_Init,
    PokteQuizTrio_RunStateAndTurn,
    RemoveActorState,
};

/* 0x800EB0B4 */
void (*g_pokteQuizTrioSteps[2])(Actor *self, PokteQuizTrioData *data) = {
    PokteQuizTrio_TalkWhenExamined,
    PokteQuizTrio_TalkToPlayer,
};
