#include "balfura_geetz_gatz_data.h"
#include "callbacks_entity.h"
#include "common_unit_work.h"
#include "dialogue_event.h"
#include "effects_small.h"
#include "entity.h"
#include "entity_helpers.h"
#include "event_scene.h"
#include "fixed_point.h"
#include "flag_names.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "geetz_wingtip_trail_work.h"
#include "jagd_krabbe.h"
#include "random.h"
#include "scalar_types.h"
#include "servbot_mole.h"
#include "state_tables.h"
#include "tanks.h"
#include "player_struct.h"
#include "geetz_calls.h"
#include "math_macros.h"
#include "sound_names.h"
#include "scene_entity_functions.h"

#define GEETZ_BATTLE_MESSAGE_STARTED 0x800000

/* 0x800EA7EC */
void Gatz_GrampsShipScene_FlyInOnCue5(Actor *self, EventScene *scene)
{
    GatzSceneData *data = (GatzSceneData *)&self->data;
    switch (self->state) {
        case 0:
            if (AttachEntityModelDefault(self) == 0) {
                RemoveActor(self);
                return;
            }
            self->collisionShape = &g_gatzGrampsShipSceneCollisionShape;
            ZeroWordRange(data, &self->data.words[7]);
            ENTITY_START_STATE(self, 1);
            self->animation = 1;
            self->previousAnimation = ANIMATION_NONE;
            self->velocity.z = 0;
            self->velocity.y = 0;
            self->velocity.x = 0;
            self->acceleration.z = 0;
            self->acceleration.y = 0;
            self->acceleration.x = 0;
            data->animationFrame = 0;
            Gatz_GrampsShipScene_SpawnYuna(self);
            self->position.components.x.parts.units = -1024;
            self->position.components.y.parts.units = -512;
            self->rotation.roll = 128;
            data->frameCount = 0;
            break;
        case 1:
            if (scene->cue == 5) {
                switch (self->step) {
                    case 0:
                        self->velocity.x = -1024;
                        self->acceleration.x = 32;
                        self->velocity.y = -512;
                        self->acceleration.y = 16;
                        self->step = 1;
                    case 1:
                        if (self->velocity.x == -64) {
                            self->velocity.x = -64;
                            self->acceleration.x = 0;
                            self->velocity.y = -32;
                            self->acceleration.y = 0;
                            self->step = 2;
                        }
                    case 2:
                        if (self->position.components.x.parts.units >= 0) {
                            self->position.components.x.value = 0;
                            self->position.components.y.value = -0x4000000;
                            self->velocity.x = 0;
                            self->velocity.y = 0;
                            self->acceleration.x = 0;
                            self->acceleration.y = 0;
                            self->step = 3;
                        }
                        break;
                }
            } else {
                ENTITY_START_STATE(self, 2);
            }
            break;
        case 2:
            if (scene->cue != 6) {
                ENTITY_START_STATE(self, 3);
            }
            break;
        case 3:
            if (scene->cue == 7 && self->step == 0) {
                self->acceleration.x = 16;
                self->acceleration.y = 12;
                self->acceleration.z = -8;
                self->step++;
            }
            break;
    }
}

/* 0x800E9E88 */
void GeetzBattle_MakeAttackPass(Actor *self)
{
    GeetzSideParts *parts;
    short taunt;
    GeetzData *data = BALFURA_BOSS_DATA(self);
    parts = data->sideParts;
    if ((data->statusData.status & GEETZ_PAST_PLAYER) == 0) {
        uint32_t status;
        GeetzBattle_TurnRollToward(self, 0, 32);
        GeetzBattle_TurnPitchToward(self, data->pitchToPlayer, 128);
        if (data->distanceToTarget > 4096) {
            GeetzBattle_TurnYawToward(self, data->headingToTarget, 8);
        }
        if (self->rotation.roll == 0 && (data->statusData.status & GEETZ_PASS_SOUND_PLAYED) == 0) {
            data->statusData.status |= GEETZ_PASS_SOUND_PLAYED;
            PlaySoundAt(SOUND_GEETZ_DIVE, 0);
        }
        status = data->statusData.status;
        if ((status & GEETZ_ATTACK_CHOSEN) == 0) {
            if (status & GEETZ_BELOW_QUARTER_LIFE) {
                data->statusData.status = status | GEETZ_LANDING;
                self->velocity.z = 2048;
                self->animation = 5;
                self->step = 3;
                ENTITY_RESET_PHASE(self);
                return;
            }
            NEXT_RANDOM2();
            switch (g_randomSeed & 0xf) {
                case 0:
                case 1:
                case 2:
                    data->statusData.status &= ~GEETZ_PLAIN_PASS;
                    self->step = 2;
                    ENTITY_RESET_PHASE(self);
                    return;
                case 3:
                case 4:
                case 5:
                case 6:
                case 7:
                    data->statusData.status =
                        (data->statusData.status | (GEETZ_ATTACK_CHOSEN | GEETZ_FIRE_SHOCKWAVES)) & ~GEETZ_PLAIN_PASS;
                    ENTITY_RESET_PHASE(self);
                    if (self->statsRow == 0 && GetMessageBoxStatus(4) == 0 &&
                        ((data->statusData.status & GEETZ_BATTLE_MESSAGE_STARTED) == 0 || (NEXT_RANDOM2() & 1) == 0)) {
                        data->statusData.status |= GEETZ_BATTLE_MESSAGE_STARTED;
                        OpenMessageBox(4, DIALOGUE_TEXT_TABLE, 0x10);
                    }
                    break;
                case 8:
                case 9:
                case 10:
                    data->statusData.status =
                        (data->statusData.status | (GEETZ_ATTACK_CHOSEN | GEETZ_FIRE_FROM_SIDE_PARTS)) &
                        ~GEETZ_PLAIN_PASS;
                    ENTITY_RESET_PHASE(self);
                    if (self->statsRow == 0 && GetMessageBoxStatus(4) == 0 &&
                        ((data->statusData.status & GEETZ_MESSAGE_14_SHOWN) == 0 || (NEXT_RANDOM2() & 1) == 0)) {
                        data->statusData.status |= GEETZ_MESSAGE_14_SHOWN;
                        OpenMessageBox(4, DIALOGUE_TEXT_TABLE, 0x14);
                    }
                    break;
                case 11:
                case 12:
                case 13:
                case 14:
                case 15:
                    status = data->statusData.status;
                    if ((status & GEETZ_PLAIN_PASS) == 0) {
                        data->statusData.status = status | (GEETZ_ATTACK_CHOSEN | GEETZ_PLAIN_PASS);
                    } else {
                        data->statusData.status =
                            (status & ~GEETZ_PLAIN_PASS) | (GEETZ_ATTACK_CHOSEN | GEETZ_FIRE_FROM_SIDE_PARTS);
                        ENTITY_RESET_PHASE(self);
                        if (self->statsRow == 0 && GetMessageBoxStatus(4) == 0 &&
                            ((data->statusData.status & GEETZ_MESSAGE_14_SHOWN) == 0 || (NEXT_RANDOM2() & 3) == 0)) {
                            data->statusData.status |= GEETZ_MESSAGE_14_SHOWN;
                            OpenMessageBox(4, DIALOGUE_TEXT_TABLE, 0x14);
                        }
                    }
                    break;
            }
        }
        if (data->statusData.status & GEETZ_FLINCHED) {
            self->animation = 5;
            self->previousAnimation = 0;
        }
#if MML2_REGION_JP
        if (data->distanceToTarget < 1024)
#else
        taunt = self->rotation.heading - data->headingToTarget;
        if (taunt >= 2048) {
            taunt -= 4096;
        }
        if (taunt < -2048) {
            taunt += 4096;
        }
        if (data->distanceToTarget < 1024 || ABS(taunt) >= 1024)
#endif
        {
            data->statusData.status =
                (data->statusData.status | GEETZ_PAST_PLAYER) & ~(GEETZ_ATTACK_CHOSEN | GEETZ_PASS_SOUND_PLAYED);
        }
    } else {
        uint32_t status;
        if (self->rotation.pitch > -16) {
            GeetzBattle_TurnPitchToward(self, -16, 40);
        } else {
            GeetzBattle_TurnPitchToward(self, -48, 1);
        }
        if ((data->statusData.status & GEETZ_CLIMB_STARTED) == 0 && data->distanceToTarget > 2048) {
            data->statusData.status |= GEETZ_CLIMB_STARTED;
            self->animation = 1;
            self->previousAnimation = 0;
        }
        if (!(data->statusData.status & (GEETZ_BELOW_HALF_LIFE | GEETZ_BELOW_QUARTER_LIFE | GEETZ_PASS_SOUND_PLAYED)) &&
            data->distanceToTarget > 4096) {
            status = data->statusData.status |= GEETZ_PASS_SOUND_PLAYED;
            if ((status & GEETZ_SKIP_NEXT_TAUNT) == 0) {
                data->statusData.status = status | GEETZ_SKIP_NEXT_TAUNT;
                taunt = NEXT_RANDOM2() & 3;
                if (parts->lastTaunt == taunt) {
                    taunt = (taunt + 1) & 3;
                }
                parts->lastTaunt = taunt;
                switch (taunt) {
                    case 0:
                        PlaySoundAt(SOUND_GEETZ_TAUNT_1, 0);
                        if (NEXT_RANDOM2() & 8) {
                            data->statusData.status &= ~GEETZ_SKIP_NEXT_TAUNT;
                        }
                        break;
                    case 1:
                        PlaySoundAt(SOUND_GEETZ_TAUNT_2, 0);
                        if (NEXT_RANDOM2() & 8) {
                            data->statusData.status &= ~GEETZ_SKIP_NEXT_TAUNT;
                        }
                        break;
                    case 2:
                        PlaySoundAt(SOUND_GEETZ_TAUNT_3, 0);
                        if (NEXT_RANDOM2() & 8) {
                            data->statusData.status &= ~GEETZ_SKIP_NEXT_TAUNT;
                        }
                        break;
                    default:
                        data->statusData.status &= ~GEETZ_SKIP_NEXT_TAUNT;
                        break;
                }
            } else {
                data->statusData.status = status & ~GEETZ_SKIP_NEXT_TAUNT;
            }
        }
        if (data->distanceToTarget > 8192) {
            if ((data->statusData.status & GEETZ_POSITIVE_BANK) == 0)
                taunt = -1024;
            else
                taunt = 1024;
            GeetzBattle_TurnRollToward(self, taunt, 64);
            data->statusData.status &=
                ~(GEETZ_PAST_PLAYER | GEETZ_CLIMB_STARTED | GEETZ_BANK_CHOSEN | GEETZ_PASS_SOUND_PLAYED);
            data->goalPitch = -(16 + (NEXT_RANDOM2() & 0x1f));
            if (data->statusData.status & GEETZ_POSITIVE_BANK) {
                self->pitchSpeed = -24;
            } else {
                self->pitchSpeed = 24;
            }
            self->velocity.z = 4096;
            self->step = 1;
            if (self->statsRow == 0 && GetMessageBoxStatus(4) == 0) {
                GeetzBattle_ShowRandomMessage(self);
            }
        } else if (data->distanceToTarget > 6656) {
            if ((data->statusData.status & GEETZ_BELOW_HALF_LIFE) && g_player.life >= 0) {
                SetGameFlag(FLAG_SULPHUR_BOTTOM_DECK_SCENE_5A_REQUESTED);
            }
            if ((data->statusData.status & GEETZ_BANK_CHOSEN) == 0) {
                data->statusData.status |= GEETZ_BANK_CHOSEN;
                if (NEXT_RANDOM2() & 1) {
                    data->statusData.status |= GEETZ_POSITIVE_BANK;
                    self->animation = 3;
                } else {
                    self->animation = 2;
                }
                self->previousAnimation = 0;
            } else {
                if ((data->statusData.status & GEETZ_POSITIVE_BANK) == 0)
                    taunt = -1024;
                else
                    taunt = 1024;
                GeetzBattle_TurnRollToward(self, taunt, 64);
            }
        } else if (data->statusData.status & GEETZ_FLINCHED) {
            self->animation = 5;
            self->previousAnimation = 0;
        }
    }
    if (data->statusData.status & GEETZ_FIRE_SHOCKWAVES) {
        GeetzBattle_FireGroundShockwaveBarrage(self);
    }
    if (data->statusData.status & GEETZ_FIRE_FROM_SIDE_PARTS) {
        GeetzBattle_FireFromSideParts(self);
    }
}
