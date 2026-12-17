#include "sera.h"
#include "sera_first_form_states.h"
#include "state_tables.h"
#include "scalar_types.h"

void SeraFirstForm_Hover(Actor *self, SeraFirstFormData *data);
void SeraFirstForm_TeleportInAndChooseAttack(Actor *self, SeraFirstFormData *data);
void SeraFirstForm_TeleportAway(Actor *self, SeraFirstFormData *data);
void SeraFirstForm_FireHomingShots(Actor *self, SeraFirstFormData *data);
void SeraFirstForm_DashAttack(Actor *self, SeraFirstFormData *data);
void SeraFirstForm_SlamWithCirclingOrbs(Actor *self, SeraFirstFormData *data);
void SeraFirstForm_FireExplodingShots(Actor *self, SeraFirstFormData *data);

/* 0x800FB080 */
SeraFirstFormStateFunc g_seraFirstFormFightSteps[] = {
    SeraFirstForm_Hover,
    SeraFirstForm_TeleportInAndChooseAttack,
    SeraFirstForm_TeleportAway,
    SeraFirstForm_FireHomingShots,
    SeraFirstForm_DashAttack,
    SeraFirstForm_SlamWithCirclingOrbs,
    SeraFirstForm_FireExplodingShots,
};

/* 0x800FB068 */
signed char g_seraFirstFormPartFadeDelays[12] = {
    18, 16, 18, 19, 20, 18, 19, 20, 22, 24, 24, 0,
};

/* 0x800FB1D4 */
int16_t g_seraRandomUnitSpots[52] = {
    -96, -320, -504, -92, -320, -504, -16, -384, -456, 56,   -432, -472, -24, -288, -456, 48,  -208, -400,
    -32, -168, -472, -32, -208, -432, -96, -336, -568, -80,  -400, -552, -24, -400, -552, -24, -480, -544,
    0,   -352, -528, -16, -448, -560, 32,  -472, -552, -104, -472, -552, -1,  -1,   -1,   0,
};
