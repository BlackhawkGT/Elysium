#include "entity.h"
#include "game_functions.h"
#include "game_globals.h"
#include "golbesh_horokko.h"
#include "random.h"
#include "scalar_types.h"

/* 0x800E82B8 */
void JumpingHorokko_StartJump(Actor *self)
{
    uint32_t random;
    self->animation = 1;
    *(uint32_t *)&self->velocity = 0;
    self->velocity.z = -384;
    self->acceleration.z = -16;
    random = NEXT_RANDOM_SEED2(g_randomSeed);
    g_randomSeed = random;
    HOROKKO_DATA(self)->turnDirectionData.turnDirection = random & 1;
    ResetScale(self);
    self->engineFlags = self->engineFlags & ~ENGINE_ALWAYS_IN_VIEW;
}

/* 0x800E9050 */
void JumpingHorokko_WaitForFlagThenCircle(Actor *self)
{
    HorokkoData *data = HOROKKO_DATA(self);
    uint32_t seed;
    int gameFlag;
    if (self->phase == 0) {
        data->status = 0;
        self->animation = 0;
        *(uint32_t *)&self->velocity = 0;
        self->velocity.z = 0;
        self->acceleration.z = 0;
        seed = (g_randomSeed * 2 + (g_randomSeed >> 31) + 1) ^ RANDOM_SEED_XOR;
        g_randomSeed = seed;
        data->turnDirectionData.turnDirection = seed & 1;
        ResetScale(self);
        self->phase = 1;
        self->engineFlags &= ~ENGINE_ALWAYS_IN_VIEW;
    }
    gameFlag = self->spawn.values.spawnValue2;
    /* gameFlag is sign-extended, so it never equals 0xFFFF and the flag is always checked. */
    if (gameFlag != 0xFFFF && IsGameFlagSet(gameFlag) != 0) {
        data->mode = 0;
        self->step = 4;
        ENTITY_RESET_PHASE(self);
    }
}
