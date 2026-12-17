#include "character_functions.h"
#include "common_unit_work.h"
#include "effects_small.h"
#include "entity.h"
#include "event_scene.h"
#include "fixed_point.h"
#include "flag_names.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "geetz_wingtip_trail_work.h"
#include "jagd_krabbe.h"
#include "object_functions.h"
#include "random.h"
#include "scalar_types.h"
#include "state_tables.h"
#include "tanks.h"
#include "townsperson.h"
#include "townsperson_route_branch.h"

/* 0x800EABEC */
void Townsperson_JunkShopScene_Joe(Actor *self, EventScene *scene)
{
    TownspersonHeadLookData *data = TOWNSPERSON_HEAD_LOOK_DATA(self);
    switch (self->state) {
        case 0:
            if (AttachEntityModelVariant(self, &self->variant) == 0) {
                RemoveActor(self);
                return;
            }
            self->collisionShape = &g_townspersonYosyonkeShopsCollisionShape;
            ZeroWordRange(&self->data, &self->data.words[7]);
            ENTITY_START_STATE(self, 1);
            self->animation = 6;
            self->previousAnimation = ANIMATION_NONE;
            data->animationFlags &= ~TOWNSPERSON_HOLD_ANIMATION;
            self->headTurnData.headTurn = 0;
            self->headPitchData.headPitch = 0;
            return;
        case 1:
            if (scene->cue == 1) {
                ENTITY_START_STATE(self, 2);
            }
            break;
        case 2:
            switch (self->phase) {
                case 0:
                    if (IsGameFlagSet(0x680) == 0) {
                        break;
                    }
                    self->animation = 7;
                    self->phase = 1;
                case 1:
                    if (TurnEntityToward((EntityBody *)self, 3072, 128) == 0) {
                        self->phase = 2;
                    }
                case 2:
                    MovePositionAtHeading(&self->position.coordinates, 3072, 0, 0, -64);
            }
            if (scene->cue == 2) {
                ENTITY_START_STATE(self, 3);
            }
            break;
        case 3:
            switch (self->phase) {
                case 0:
                    if (TurnEntityToward((EntityBody *)self, 3072, 128) == 0) {
                        self->phase = 1;
                    }
                case 1:
                    MovePositionAtHeading(&self->position.coordinates, 3072, 0, 0, -64);
            }
            if (scene->cue == 3) {
                ENTITY_START_STATE(self, 4);
            }
            break;
        case 4:
            if (scene->cue == 4) {
                ENTITY_START_STATE(self, 5);
            }
            break;
        case 5:
            return;
    }
}

/* 0x800ECEB8 */
void Townsperson_JoesLabScene_Roll(Actor *self, EventScene *scene)
{
    TownspersonHeadLookData *data = TOWNSPERSON_HEAD_LOOK_DATA(self);
    switch (self->state) {
        case 0:
            if (AttachEntityModelVariant(self, &self->variant) == 0) {
                RemoveActor(self);
                return;
            }
            self->collisionShape = &g_townspersonYosyonkeACollisionShape;
            ZeroWordRange(&self->data, &self->data.words[7]);
            ENTITY_START_STATE(self, 1);
            self->animation = 0;
            self->previousAnimation = ANIMATION_NONE;
            data->animationFlags |= TOWNSPERSON_HOLD_ANIMATION;
            self->headTurnData.headTurn = 0;
            self->headPitchData.headPitch = 0;
            break;
        case 1:
            switch (self->step) {
                case 0:
                    if (scene->cueTime == 20) {
                        data->headFollows = 1;
                        data->headTurnSpeed = 64;
                        data->lookHeading = 800;
                        self->step = 1;
                    }
                    break;
                case 1:
                    TurnEntityToward((EntityBody *)self, 2048, 96);
                    if (scene->cueTime == 28) {
                        self->animation = 2;
                        data->animationFrame = 6;
                        data->animationFlags &= ~TOWNSPERSON_HOLD_ANIMATION;
                        self->step++;
                    }
                    break;
                case 2:
                    TurnEntityToward((EntityBody *)self, 2048, 64);
                    MovePositionAtHeading(&self->position.coordinates, 2048, 0, 0, -384);
                    if (scene->cueTime == 32) {
                        self->step++;
                    }
                    break;
                case 3:
                    TurnEntityToward((EntityBody *)self, 1024, 64);
                    MovePositionAtHeading(&self->position.coordinates, 2048, 0, 0, -384);
                    if (scene->cueTime == 40) {
                        self->step++;
                    }
                    break;
                case 4:
                    TurnEntityToward((EntityBody *)self, 1024, 64);
                    MovePositionAtHeading(&self->position.coordinates, 1024, 0, 0, -192);
                    if (scene->cueTime == 80) {
                        self->step++;
                    }
                    break;
                case 5:
                    break;
            }
            if (scene->cue == 1) {
                ENTITY_START_STATE(self, 2);
            }
            break;
        case 2:
            switch (self->phase) {
                case 0:
                    FIObjectPlaced(self); /* frame interpolation */
                    self->position.components.x.parts.units = -240;
                    self->position.components.y.parts.units = 0;
                    self->position.components.z.parts.units = 128;
                    self->rotation.heading = 4080;
                    self->animation = 0;
                    data->animationFrame = 0;
                    data->animationFlags &= ~TOWNSPERSON_HOLD_ANIMATION;
                    self->headTurnData.headTurn = 0;
                    self->headPitchData.headPitch = -512;
                    data->headTurnSpeed = 0;
                    data->lookHeading = 0;
                    data->lookY = 0;
                    self->phase = 1;
                    break;
                case 1:
                    if (scene->cuePhase == 4) {
                        data->headTurnSpeed = 96;
                        data->lookHeading = 3328;
                        data->lookY = -512;
                        self->phase = 2;
                    }
                    break;
                case 2:
                    break;
            }
            if (scene->cue == 2) {
                ENTITY_START_STATE(self, 3);
            }
            break;
        case 3:
            if (scene->cue == 3) {
                ENTITY_START_STATE(self, 4);
            }
            break;
        case 4:
            if (scene->cuePhase == 0) {
                self->rotation.heading = 3456;
            }
            if (scene->cue == 4) {
                ENTITY_START_STATE(self, 5);
            }
            break;
        case 5:
            switch (self->phase) {
                case 0:
                    data->headTurnSpeed = 96;
                    data->lookHeading = 3152;
                    data->lookY = 0;
                    self->phase = 1;
                    break;
                case 1:
                    if (TurnEntityToward((EntityBody *)self, 3360, 96) == 0) {
                        self->phase = 2;
                    }
                    break;
                case 2:
                    break;
            }
            break;
    }
}
