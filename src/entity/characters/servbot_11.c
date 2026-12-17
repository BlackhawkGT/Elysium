#include "actor_damage_data.h"
#include "angles.h"
#include "callbacks_entity.h"
#include "cannon_fish_snowlbit.h"
#include "common_unit_work.h"
#include "dialogue_event.h"
#include "effects_small.h"
#include "entity.h"
#include "event_scene.h"
#include "fixed_point.h"
#include "flag_names.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "geetz_wingtip_trail_work.h"
#include "menu_data.h"
#include "model_state_views.h"
#include "player.h"
#include "player_struct.h"
#include "random.h"
#include "scalar_types.h"
#include "scene_entity_functions.h"
#include "servbot.h"
#include "servbot_helpers.h"
#include "state_tables.h"
#include "tanks.h"
#include "weapon_functions.h"
#include "world_functions.h"
#include "machine_master_callbacks.h"
#include "character_functions.h"
#include "hit_record.h"
#include "tron_story.h"
#include "sound_names.h"

/* 0x800F04F0 */
int MachineGunCannon_TakeDamage(Actor *self, MachineGunCannonData *data)
{
    int hitResult;
    uint32_t damage;
    damage = data->hit.flags & HIT_DAMAGE;
    if ((data->hit.flags & HIT_FROM_PLAYER) != 0 && damage != 0) {
        hitResult = 1;
        self->tint = ENTITY_TINT_FLASH;
        PlaySoundAt(SOUND_ENEMY_HIT, &self->position.coordinates);
        data->damageTaken += (short)damage;
        if (data->damageTaken > 32) {
            hitResult = 2;
        }
        if (AddEntityLife(self, -damage) != 0) {
            hitResult = -1;
        }
    } else {
        hitResult = 0;
        data->damageTaken--;
        if (data->damageTaken < hitResult) {
            data->damageTaken = hitResult;
        }
    }
    return hitResult;
}

/* 0x800E96A4 */
int Juraid_TakeDamage(Actor *self)
{
    ActorDamageData *data;
    uint32_t hit;
    int damage;
    int hitResult;
    int amount;

    damage = 0;
    hitResult = damage;
    data = (ActorDamageData *)&self->data;
    hit = data->hits[0].flags;
    amount = hit & HIT_DAMAGE;
    if (amount != 0 && (hit & (HIT_FROM_PLAYER | HIT_KNOCKDOWN)) != 0)
        damage = amount;
    hit = data->hits[1].flags;
    amount = hit & HIT_DAMAGE;
    if (amount != 0 && (hit & (HIT_HEAVY | HIT_KNOCKDOWN)) != 0) {
        damage += amount;
        if (amount >= 32) {
            PlaySoundAt(SOUND_ENEMY_HIT_HARD, &self->position.coordinates);
            hitResult = 1;
        }
    }
    if (AddEntityLife(self, -damage) != 0)
        hitResult = 2;
    if (damage != 0) {
        self->tint = ENTITY_TINT_FLASH;
        PlaySoundAt(SOUND_ENEMY_HIT, &self->position.coordinates);
        if (data->hitStatus != 0)
            data->hitStatus |= 0x80;
    }
    return hitResult;
}

/* 0x800EB3D4 */
void Servbot_RunStep(Actor *self)
{
    int dialogueMode;
    ServbotData *data;
    int hitResult;
    data = SERVBOT_DATA(self);
    if ((data->behavior & SERVBOT_NO_TALK) == 0) {
        if (IsPlayerExaminingEntity(self) != 0 && g_dialogueEvent.active == 0) {
            if (self->spawn.settings.spawnSetting2 & 0x40)
                dialogueMode = 0x10;
            else
                dialogueMode = 0;
            BeginDialogueWithEntity((EntityBody *)self, dialogueMode, 0, self->spawn.settings.spawnSetting4);
            self->step = 2;
            ENTITY_RESET_PHASE(self);
        }
    }
    if ((data->behavior & SERVBOT_IGNORES_HITS) == 0 && g_dialogueEvent.active == 0) {
        hitResult = Servbot_CheckHit(self);
        if ((data->behavior & SERVBOT_NO_HIT_REACTION) == 0) {
            switch (hitResult) {
                case 1:
                    data->lookMode = 1;
                    if ((uint32_t)(ShortestAngleDelta12(self->rotation.heading, self->headTurnData.hitHeading) +
                                   ANGLE_90) < ANGLE_180) {
                        self->step = 6;
                    } else {
                        self->step = 8;
                    }
                    ENTITY_RESET_PHASE(self);
            }
        }
    }
    g_servbotSteps[self->step](self);
    Servbot_SteerByMode(self);
    if (data->lookHoldTimer != 0) {
        data->lookHoldTimer--;
        data->goalTurn = 0;
        data->goalTilt = 0;
    }
    TurnByteAngleFast(self, (PokteQuizTrioData *)data);
    TurnByteAngleSlow(self, (PokteQuizTrioData *)data);
    if (Servbot_MoveWithCollision(self) != 0) {
        switch (data->ledgeReaction) {
            case 1:
                self->step = 10;
                ENTITY_RESET_PHASE(self);
                break;
            case 2:
                self->step = 11;
                ENTITY_RESET_PHASE(self);
                break;
        }
    }
    if ((self->flags & ENTITY_ACTIVE) != 0 && g_dialogueEvent.active == 0) {
        if (TryPlayerLiftEntity(self, 0) != 0) {
            ENTITY_START_STATE(self, 2);
            SERVBOT_DATA(self)->behavior |= 8;
        }
    }
}

/* 0x800EC394 */
int Servbot_Kimotoma_ApplyDamage(Actor *self)
{
    int died;
    uint32_t damage;
    damage = SERVBOT_THROWER_DATA(self)->hit.flags & HIT_DAMAGE;
    if (damage != 0) {
        self->tint = ENTITY_TINT_FLASH;
        PlaySoundAt(SOUND_ENEMY_HIT, &self->position.coordinates);
        died = AddEntityLife(self, -damage);
        if (died != 0) {
            return 2;
        }
        return 1;
    }
    return 0;
}

extern ActorSceneFunc g_servbotEndingSteps[];

/* 0x800E8584 */
void Servbot_Ending_RunStep(Actor *self, void *context)
{
    g_servbotEndingSteps[self->step](self, &g_eventScene);
}

extern ActorSceneFunc g_servbotCutsceneScripts[];

/* 0x800EBFC4 */
void Servbot_Cutscene_RunVariant(Actor *self, EventScene *scene)
{
    g_servbotCutsceneScripts[self->variant](self, &g_eventScene);
}
