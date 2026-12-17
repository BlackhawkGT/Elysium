#include "birdbot_pilot_setup.h"
#include "player.h"
#include "birdbot.h"
#include "callbacks_entity.h"
#include "character_functions.h"
#include "effects_small.h"
#include "entity.h"
#include "event_scene.h"
#include "fixed_point.h"
#include "flag_names.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "jagd_krabbe.h"
#include "object_functions.h"
#include "scalar_types.h"
#include "state_tables.h"
#include "birdbot_dock_scene.h"

/* 0x800ED564 */
void Birdbot_GlydesBaseA_BlinkTwiceAndAnimateOnSignal(Actor *self)
{
    uint8_t *data = self->data.bytes;
    EventScene *scene = &g_eventScene;
    BirdbotPilot_GlydesBaseA_BlinkPartsDuringCue(self, (struct BirdbotData *)data, 15, 30);
    BirdbotPilot_GlydesBaseA_BlinkPartsDuringCue(self, (struct BirdbotData *)data, 40, 60);
    switch (scene->cueTime) {
        case 15:
        case 40:
            BIRDBOT_DATA(self)->sceneTimer = 1;
            break;
        case 30:
        case 60:
            BirdbotPilot_ShowSecondBlinkPart(self, (struct BirdbotData *)self->data.bytes);
            break;
    }
    switch (self->step) {
        case 0:
            if ((signed char)self->spawn.settings.spawnSetting != (signed char)self->spawn.settings.spawnSetting2) {
                self->step = 1;
                self->animation = 70;
                self->spawn.settings.spawnSetting2 = self->spawn.settings.spawnSetting;
            }
            break;
        case 1:
            if ((signed char)self->spawn.settings.spawnSetting != (signed char)self->spawn.settings.spawnSetting2) {
                self->step = 2;
                self->animation = 71;
                self->spawn.settings.spawnSetting2 = self->spawn.settings.spawnSetting;
            }
            break;
    }
}

/* 0x800EB698 */
void Birdbot_NinoRoofScene_Variant2_Init(Actor *self)
{
    BirdbotData *data = BIRDBOT_DATA(self);
    if (AttachEntityModelVariant(self, g_birdbotNinoRoofSceneVariant2Models + self->variant) == 0) {
        RemoveActor(self);
        return;
    } else {
        int16_t life;
        self->flags |= ENTITY_VISIBLE;
        self->animation = g_birdbotNinoRoofSceneVariant2Animations[self->variant];
        self->previousAnimation = ANIMATION_NONE;
        life = 1;
        self->maxLife = life;
        self->life = life;
        self->rotation.roll = 0;
        self->rotation.pitch = 0;
        self->collisionShape = &g_birdbotNinoRoofSceneVariant2CollisionShape;
        self->extraCollisionShapes = 0;
        self->extraCollisionShapeCount = 0;
        self->airborne = 0;
        self->onEntity = 0;
        ZeroWordRange(data, &self->data.words[7]);
        ENTITY_START_STATE(self, 1);
        self->parts[2].display &= ~PART_HIDDEN;
        *(signed char *)&self->parts[6].display |= PART_HIDDEN;
        *(signed char *)&self->parts[7].display |= PART_HIDDEN;
        *(signed char *)&self->parts[8].display |= PART_HIDDEN;
        switch (self->variant) {
            case 0:
            case 1:
            case 2:
            case 3:
            case 4:
                Birdbot_ShowSecondBlinkPart(self, data);
                break;
            case 5:
                data->heldModelData.damage.damageTaken = 1;
                data->turnSteps = 16;
                data->hitReactionData.startDelay = (self->index - ACTOR_FIRST_INDEX) * 8;
                break;
        }
        Birdbot_NinoRoofScene_Variant2_Run(self);
    }
}

/* 0x80107458 */
uint8_t g_birdbotNinoRoofSceneVariant2Models[8] = { 0, 0, 1, 2, 3, 0, 0, 0 };

/* 0x80107460 */
uint8_t g_birdbotNinoRoofSceneVariant2Animations[8] = { 0, 0, 5, 2, 4, 2, 0, 0 };
