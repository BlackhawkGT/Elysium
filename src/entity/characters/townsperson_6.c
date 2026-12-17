#include "callbacks_entity.h"
#include "dialogue_event.h"
#include "effects_small.h"
#include "entity.h"
#include "event_scene.h"
#include "fixed_point.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "golbesh_horokko.h"
#include "jakko.h"
#include "menu_data.h"
#include "minimap_runtime_state.h"
#include "player.h"
#include "player_position_words.h"
#include "player_views.h"
#include "reaverbot_functions.h"
#include "roll_scene.h"
#include "scalar_types.h"
#include "scene_entity_functions.h"
#include "stage_data.h"
#include "state_tables.h"
#include "struct_copies.h"
#include "townsperson.h"
#include "weapon_functions.h"
#include "world_functions.h"
#include "boss_functions.h"
#include "entity_helpers.h"
#include "character_functions.h"
#include "entity_animation_functions.h"

/* 0x800EAE20 */
void Golbesh_LandAndRecoverFromHit(Actor *self)
{
    uint32_t landed;
    switch (self->phase) {
        case 0:
            landed = Golbesh_MoveInArcAndBounce(self, self->moveHeading);
            if (landed != 0) {
                self->airborne = 0;
                self->animation++;
                GOLBESH_DATA(self)->canTurn = 1;
                ENTITY_START_PHASE(self, 1);
            }
            break;
        case 1:
            if ((*(signed char *)&self->animationStatus & ANIMATION_FINISHED) != 0) {
                self->animation++;
                self->phase++;
                return;
            }
            break;
        case 2:
            if ((*(signed char *)&self->animationStatus & ANIMATION_FINISHED) != 0) {
                Golbesh_CheckPlayerInRange(self);
                return;
            }
            break;
    }
}

/* 0x800E7690 */
void Townsperson_RunBehaviorSteps(Actor *self)
{
    int dialogueMode;
    TownspersonData *data = TOWNSPERSON_DATA(self);
    int result;
    if (((data->behavior & TOWNSPERSON_IGNORES_BUMPS) == 0) && (self->touchedEntity != 0)) {
        result = IsTouchedEntityPlayer(self);
        if (result != 0) {
            data->partner = self->touchedEntity;
            self->step = 4;
            ENTITY_RESET_PHASE(self);
        }
    }
    if ((data->behavior & TOWNSPERSON_IGNORES_EXAMINE) == 0) {
        result = IsPlayerExaminingEntity(self);
        if ((result != 0) && (g_dialogueEvent.active == 0)) {
            if (self->spawn.settings.spawnSetting2 & 0x40)
                dialogueMode = 0x10;
            else
                dialogueMode = 0;
            BeginDialogueWithEntity((EntityBody *)self, dialogueMode, 0, (uint16_t)self->spawn.settings.spawnSetting4);
            self->step = 2;
            ENTITY_RESET_PHASE(self);
        }
    }
    g_townspersonBehaviorSteps[self->step](self);
    Townsperson_LookByMode(self);
    if (data->lookHoldTimer != 0) {
        data->lookHoldTimer--;
        data->headTiltData.tilt.goalTurn = 0;
        data->headTiltData.tilt.goalTilt = 0;
    }
    Townsperson_StepHeadTurnTowardGoal(self, data);
    Townsperson_StepHeadTiltTowardGoal(self, data);
}

/* 0x800E7DAC */
void UpdateRoll_NinoRoofScene(Actor *self)
{
    JakkoSceneData *data = JAKKO_SCENE_DATA(self);
    Actor *parent;
    int32_t placeFromParent[4];
    self->previousAnimation = self->animation;
    self->previousPosition = self->position.coordinates;
    SAVE_PREVIOUS_FACING(self);
    self->tint = ENTITY_TINT_NORMAL;
    self->wasAirborne = self->airborne;
    self->wasOnEntity = self->onEntity;
    g_rollNinoRoofSceneStates[self->state](self);
    if ((self->flags & ENTITY_ACTIVE) == 0)
        return;
    if ((data->shadowXData.scene.sceneFlag & 1) == 0) {
        parent = data->animationFlagsData.parent;
        switch (self->variant) {
            case 0:
            case 1:
            case 2:
                RotateVectorY(placeFromParent, parent->rotation.heading, 3328, 64, 64);
                break;
            case 3:
            case 4:
                RotateVectorY(placeFromParent, parent->rotation.heading, 3328, 64, -128);
                break;
        }
        self->position.components.x.value = parent->position.components.x.value + placeFromParent[0];
        self->position.components.y.value = parent->position.components.y.value + placeFromParent[1];
        self->position.components.z.value = parent->position.components.z.value + placeFromParent[2];
        self->rotation.heading = parent->rotation.heading;
    }
    AdvanceFaceAnimation(self, &data->face);
    if (self->animation == self->previousAnimation) {
        if (data->shadowXData.scene.cuePlayed == 0)
            StepPrimaryAnimation(self);
        else
            ProcessPrimaryAnimationFrame(self);
        return;
    }
    SetPrimaryAnimationFrameAndUpdate(self, self->animation, 0);
}

extern ActorSceneFunc g_townspersonKimotomaESteps[];

/* 0x800E8C34 */
void Townsperson_KimotomaEVariant1_RunStep(Actor *self)
{
    g_townspersonKimotomaESteps[self->step](self, &g_eventScene);
}
