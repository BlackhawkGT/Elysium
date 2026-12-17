#include "effects_small.h"
#include "entity.h"
#include "fixed_point.h"
#include "flag_names.h"
#include "game_functions.h"
#include "game_globals.h"
#include "giwan_kuruguru.h"
#include "models_misc.h"
#include "player_views.h"
#include "reaverbot_functions.h"
#include "scalar_types.h"
#include "weapon_functions.h"
#include "world_functions.h"
#include "callbacks_entity.h"
#include "game_macros.h"
#include "giwan_action_steps.h"
#include "wrapped_weapon_updates.h"
#include "sound_names.h"

/* 0x800EB9BC */
uint32_t Giwan_SmashMapPieceWithShake(Actor *self, short *spot, int strikeLine)
{
    int smashed;
    smashed = Giwan_StrikeMapPiece(self, spot, 128, strikeLine);
    if ((0 < smashed) && ((self->animationEvents & 8) != 0)) {
        GIWAN_DATA(self)->status |= GIWAN_HOLD_ANIMATION;
        StartCameraShakeAtShortPosition(7680, 768, 512, 4096, spot);
        return 1;
    }
    return 0;
}

/* 0x800EC96C */
uint32_t Giwan_TakeDamage(Actor *self)
{
    GiwanData *data = GIWAN_DATA(self);
    uint32_t hit;
    uint32_t frontHit;
    int result;
    uint32_t damage;
    hit = data->hit.flags;
    frontHit = g_giwanFrontHit;
    damage = 0;
    if (self->moveHeading == 0) {
        if ((hit & (HIT_FROM_PLAYER | HIT_KNOCKDOWN)) != 0) {
            if ((hit & HIT_DAMAGE) != 0) {
                PlaySoundAt(SOUND_ENEMY_HIT, &self->position.coordinates);
                damage = 1;
            }
            if ((data->status & (GIWAN_ALERTED | GIWAN_TURNING_TO_PLAYER)) == 0) {
                self->step = 2;
                ENTITY_START_PHASE(self, 2);
                Giwan_ScaleParts(self, 64);
            }
        }
        if ((frontHit & 0xc0000) != 0) {
            result = ShortestAngleDelta12((int)self->rotation.heading, (int)g_giwanFrontHitRecord.heading);
            if (result + 1024U < 2048) {
                damage += frontHit & HIT_DAMAGE;
                PlaySoundAt(SOUND_ENEMY_HIT_HARD, &self->position.coordinates);
                self->step = 6;
                ENTITY_RESET_PHASE(self);
            }
        }
        if (damage != 0) {
            self->tint = ENTITY_TINT_FLASH;
            result = AddEntityLife(self, -damage);
            if (result != 0) {
                ENTITY_START_STATE(self, 3);
                return 0xffffffff;
            }
            if (((hit | frontHit) & 0x400000) != 0) {
                self->moveHeading = 20;
            }
        }
    }
    return 0;
}

/* 0x800EAE90 */
void Giwan_CallOrRecallUnits(Actor *self)
{
    if (self->phase == 0) {
        Giwan_CallUnits(self);
        return;
    }
    Giwan_RecallUnits(self);
}
