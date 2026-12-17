#include "common_entity_dispatchers.h"
#include "common_model_work_views.h"
#include "entity.h"
#include "game_globals.h"
#include "flag_names.h"
#include "player_struct.h"
#include "common_model_functions.h"
#include "player_status_particle_work.h"
#include "player_status_particles.h"
#include "game_functions.h"
#include "colors.h"
#include "random.h"

/* 0x800D57C4 */
/* The model has room for 12 particles. */
void UpdatePlayerStatusParticles(Model *self)
{
    g_playerStatusParticlesStates[self->state](self, &COMMON_MODEL_WORK_DATA(self)->statusParticles.work);
}

/* 0x800D5800 */
void PlayerStatusParticles_Init(Model *self, PlayerStatusParticleWork *data)
{
    int i;
    int bodySet;
    Player *player = &g_player;
    for (i = 0; i < 12; i++) {
        data->particles[i].x = g_player.position.components.x.parts.units + (NEXT_RANDOM2() & 0x3f) - 32;
        data->particles[i].y = g_player.position.components.y.parts.units - (NEXT_RANDOM2() & 0x7f) - 32;
        data->particles[i].z = g_player.position.components.z.parts.units + (NEXT_RANDOM2() & 0x3f) - 32;
        data->particles[i].timeLeft = i;
    }
    if ((self->variant & 0x80) != 0) {
        data->bodySet = 15;
        data->count = 12;
    } else {
        data->bodySet = 0;
        data->count = 1;
    }
    data->soundTimer = 24;
    /* i is reused for the effect kind, 1 for freezing and 0 for burning. */
    i = self->variant & 1;
    bodySet = data->bodySet;
    if (i != 0) {
        player->tint = PLAYER_FREEZING_BASE_COLOR + (bodySet << 18) - bodySet * 0x202;
    } else {
        player->tint = PLAYER_BURNING_TINT_BASE + (bodySet << 3) - bodySet * 0x80800;
    }
    DrawPlayerStatusParticles(self, data, i);
    if ((player->status & (PLAYER_FREEZING | PLAYER_ON_FREEZING_FLOOR) << (1 - i)) == 0) {
        data->bodySet = 30 - data->bodySet;
        self->state += 2;
        return;
    }
    self->state++;
}

/* 0x800D59D8 */
void PlayerStatusParticles_ShowStatus(Model *self, PlayerStatusParticleWork *data)
{
    int variant;
    int fade;
    Player *player;
    data->bodySet++;
    player = &g_player;
    if (data->bodySet > 15) {
        data->bodySet = 15;
    }
    data->count++;
    if (data->count > 12) {
        data->count = 12;
    }
    fade = data->bodySet;
    variant = self->variant & 1;
    if (variant != 0) {
        player->tint = PLAYER_FREEZING_BASE_COLOR + (fade << 18) - fade * 0x202;
    } else {
        player->tint = PLAYER_BURNING_TINT_BASE + (fade << 3) - fade * 0x80800;
    }
    DrawPlayerStatusParticles(self, data, variant);
    if ((player->status & (PLAYER_FREEZING | PLAYER_ON_FREEZING_FLOOR) << (1 - variant)) == 0 && player->life >= 0 &&
        player->action != 0xe && player->action != 0xf) {
        data->bodySet = 30 - data->bodySet;
        self->state++;
    }
}

/* 0x800D5B34 */
void PlayerStatusParticles_FadeOut(Model *self, PlayerStatusParticleWork *data)
{
    Player *player = &g_player;
    int side;
    short timer;
    int fade;
    side = self->variant & 1;
    data->bodySet += 2;
    timer = data->bodySet;
    if (timer > 31 ||
        (player->status & (PLAYER_FREEZING | PLAYER_ON_FREEZING_FLOOR) << (1 - (self->variant & 1))) != 0) {
        if (side != 0) {
            player->status &= PLAYER_STATUSES | PLAYER_FLOOR_STATUSES | PLAYER_BURNING_EFFECT_SHOWN |
                              PLAYER_NUMB_EFFECT_SHOWN | PLAYER_WEAKENED_EFFECT_SHOWN;
        } else {
            player->status &= PLAYER_STATUSES | PLAYER_FLOOR_STATUSES | PLAYER_FREEZING_EFFECT_SHOWN |
                              PLAYER_NUMB_EFFECT_SHOWN | PLAYER_WEAKENED_EFFECT_SHOWN;
        }
        player->eyeFrame = 0;
        player->mouthFrame = 0;
        RemoveModel(self);
    } else {
        fade = 31 - timer;
        if (side != 0) {
            player->tint = COLOR_NEUTRAL + (fade << 18) - fade * 0x202;
        } else {
            player->tint = COLOR_NEUTRAL + (fade << 3) - fade * 0x80800;
        }
        DrawPlayerStatusParticles(self, data, side);
    }
}
