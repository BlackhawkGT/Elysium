#include "entity.h"
#include "entity_views.h"
#include "actor_animation_status.h"
#include "game_functions.h"
#include "game_globals.h"
#include "norieibi.h"
#include "math_macros.h"
#include "reaverbot_functions.h"
#include "flag_names.h"
#include "random.h"
#include "angles.h"
#include "player_struct.h"
#include "sound_names.h"
#include "entity_allocators.h"

/* 0x800EEAF0 */
void Norieibi_CircleThenAttack(Actor *self)
{
    /* Dead code - this stack space is never used. */
    uint8_t unused[8];
    EntityPosition *position;
    short value;
    int result;
    int headingDelta;
    int turnResult;
    int distance;
    int rise;
    Model *spawnedModel;
    SceneObject *spawnedObject;
    uint32_t headingToPlayer;
    NorieibiData *data = NORIEIBI_DATA(self);
    switch (self->phase) {
        case 0:
            data->status = 4;
            self->animation = 0;
            data->animationFrame = 0;
            ACTOR_DATA(self)->velocity.xy = 0;
            self->velocity.z = ((signed char)self->spawn.settings.spawnSetting2 << 5) - 512;
            data->extra.timer = (signed char)self->spawn.settings.spawnSetting2 << 5;
            self->phase = 1;
        case 1:
            if ((data->wallHits & (NORIEIBI_CONTACT_WALL_X | NORIEIBI_CONTACT_WALL_Z)) != 0) {
                result = -512;
            } else {
                distance = GetDistanceXZ(&g_player.position.coordinates, &self->position.coordinates);
                if (distance > 1152) {
                    result = -64;
                } else {
                    result = distance < 896 ? 64 : 0;
                }
            }
            headingDelta =
                GetHeadingTo(&g_player.position.coordinates, &self->position.coordinates) + ANGLE_90 + result;
            TurnEntityToward(self, headingDelta, 64);
            MoveEntityLocal(self, 0, 0, self->velocity.z);
            if (--data->extra.timer == 0) {
                if ((signed char)self->spawn.settings.spawnSetting == 0 && (NEXT_RANDOM2() & 3) != 0) {
                    data->goalHeading = 1;
                    data->extra.timer = 48;
                    self->velocity.z = -768;
                    ENTITY_START_PHASE(self, 4);
                } else {
                    ENTITY_START_PHASE(self, 3);
                }
            }
            if ((signed char)self->spawn.settings.spawnSetting2 == 0) {
                self->step = 0;
                ENTITY_RESET_PHASE(self);
                return;
            }
            break;
        case 3:
            switch (self->subPhase) {
                case 0:
                    position = &self->position.coordinates;
                    PlaySoundAt(SOUND_NORIEIBI_DASH, position);
                    self->animation = 4;
                    data->extra.timer = 24;
                    self->velocity.z = -768;
                    data->status |= NORIEIBI_LUNGING | NORIEIBI_ATTACKING;
                    headingToPlayer = GetHeadingTo(&g_player.position.coordinates, position);
                    self->headPitchData.targetHeading = headingToPlayer - 64;
                    result = GetDistanceXZ(&g_player.position.coordinates, position);
                    result /= self->velocity.z >> 4;
                    if (result != 0) {
                        rise = (self->position.components.y.parts.units - g_player.position.components.y.parts.units +
                                128) /
                               result;
                        self->velocity.y = rise << 4;
                        value = rise << 4;
                        if (ABS(value) > 128) {
                            if (self->velocity.y > 0)
                                self->velocity.y = 128;
                            else
                                self->velocity.y = -128;
                        }
                    } else {
                        self->velocity.y = 0;
                    }
                    ++self->subPhase;
                case 1:
                    if ((ACTOR_ANIMATION_STATUS(self) & ANIMATION_FINISHED) != 0) {
                        self->animation = 5;
                        ++self->subPhase;
                    }
                case 2:
                    result = TurnEntityToward(self, self->headPitchData.targetHeading, 256);
                    if (result == 0) {
                        self->animation = 5;
                        self->subPhase = 3;
                    }
                    MoveEntityLocal(self, 0, self->velocity.y, self->velocity.z);
                    return;
                case 3:
                    if (--data->extra.timer == 0) {
                        if ((self->velocity.y >> 7) != 0) {
                            self->velocity.y = -(self->velocity.y >> 2);
                        } else {
                            self->velocity.y = -self->velocity.y;
                        }
                        self->animation = 6;
                        ++self->subPhase;
                    }
                    MoveEntityLocal(self, 0, self->velocity.y, self->velocity.z);
                    return;
                case 4:
                    self->velocity.z += 12;
                    if (self->velocity.z > -512) {
                        self->velocity.z = -512;
                    }
                    MoveEntityLocal(self, 0, self->velocity.y, self->velocity.z);
                    if (self->animationStatus != 0) {
                        self->animation = 0;
                    }
                    if ((data->wallHits & (NORIEIBI_CONTACT_WALL_X | NORIEIBI_CONTACT_WALL_Z)) != 0) {
                        self->rotation.heading -= 128;
                    }
                    result = 0;
                    if (self->velocity.y > 0) {
                        result = self->position.components.y.parts.units >= data->homeY;
                    } else if (self->position.components.y.parts.units <= data->homeY) {
                        result = 1;
                    }
                    if (result != 0) {
                        data->status &= ~(NORIEIBI_LUNGING | NORIEIBI_ATTACKING);
                        data->extra.timer = ((signed char)self->spawn.settings.spawnSetting + 1) * 40;
                        self->position.components.y.parts.units = data->homeY;
                        self->velocity.z = ((signed char)self->spawn.settings.spawnSetting2 << 5) - 512;
                        self->rotation.pitch = 0;
                        ENTITY_START_PHASE(self, 1);
                        return;
                    }
            }
            break;
        case 4:
            switch (self->subPhase) {
                case 0:
                    turnResult = TurnEntityToward(
                        self, GetHeadingTo(&g_player.position.coordinates, &self->position.coordinates) + ANGLE_180,
                        64);
                    MoveEntityLocal(self, 0, 0, self->velocity.z);
                    if (data->extra.timer != 0) {
                        --data->extra.timer;
                    }
                    if (data->extra.timer == 0 ||
                        ((data->wallHits & (NORIEIBI_CONTACT_WALL_X | NORIEIBI_CONTACT_WALL_Z)) != 0 &&
                         turnResult == 0)) {
                        data->extra.timer = 12;
                        ++self->subPhase;
                        return;
                    }
                    break;
                case 1:
                    headingToPlayer = GetHeadingTo(&g_player.position.coordinates, &self->position.coordinates);
                    TurnEntityToward(self, headingToPlayer + ANGLE_270, 64);
                    MoveEntityLocal(self, 0, 0, self->velocity.z);
                    if (data->extra.timer != 0) {
                        --data->extra.timer;
                    }
                    if (data->extra.timer == 0) {
                        data->extra.timer = 48;
                        ++self->subPhase;
                        return;
                    }
                    break;
                case 2:
                    headingToPlayer = GetHeadingTo(&g_player.position.coordinates, &self->position.coordinates);
                    headingDelta = TurnEntityToward(self, headingToPlayer, 64);
                    if (headingDelta <= 0) {
                        ++self->subPhase;
                        self->animation = 2;
                    } else {
                        if (--data->extra.timer == 0) {
                            if (data->goalHeading != 0) {
                                --data->goalHeading;
                                data->extra.timer = 48;
                                self->subPhase = 0;
                            } else {
                                ENTITY_START_PHASE(self, 3);
                            }
                        }
                    }
                    MoveEntityLocal(self, 0, 0, self->velocity.z);
                    return;
                case 3:
                    if ((ACTOR_ANIMATION_STATUS(self) & ANIMATION_FINISHED) != 0) {
                        spawnedObject = CreateStageObject();
                        if (spawnedObject != 0) {
                            PlaySoundAt(SOUND_NORIEIBI_FIRE_TORPEDO, &self->position.coordinates);
                            spawnedObject->flags = 3;
                            spawnedObject->type = 0x1e;
                            spawnedObject->spawnFlags |= 2;
                            spawnedObject->subtype = 0;
                            spawnedObject->variant = 0;
                            spawnedObject->position.components.x.parts.units = self->position.components.x.parts.units;
                            spawnedObject->position.components.y.parts.units = self->position.components.y.parts.units;
                            spawnedObject->position.components.z.parts.units = self->position.components.z.parts.units;
                            spawnedObject->rotation.pitch = 0;
                            spawnedObject->rotation.heading = self->rotation.heading;
                            spawnedObject->rotation.roll = 0;
                            spawnedObject->data.homingTorpedo.launcher = self;
                            spawnedModel = CreateStageModel();
                            if (spawnedModel != 0) {
                                spawnedModel->flags = 1;
                                spawnedModel->type = 0x48;
                                spawnedModel->subtype = 0;
                                spawnedModel->spawnFlags |= 6;
                                spawnedModel->variant = 0;
                                spawnedModel->position.components.x.parts.units =
                                    self->position.components.x.parts.units;
                                spawnedModel->position.components.y.parts.units =
                                    self->position.components.y.parts.units;
                                spawnedModel->position.components.z.parts.units =
                                    self->position.components.z.parts.units;
                                spawnedModel->rotation.pitch = 0;
                                spawnedModel->rotation.heading = self->rotation.heading;
                                spawnedModel->rotation.roll = 0;
                                spawnedModel->velocity.z = 128;
                                spawnedModel->spawn.settings.spawnSetting = 0xf;
                                spawnedModel->spawn.settings.spawnSetting2 = (NEXT_RANDOM2() & 0xf) + 0x10;
                                spawnedModel->spawn.settings.spawnSetting3 = 7;
                            }
                            spawnedModel = CreateStageModel();
                            if (spawnedModel != 0) {
                                spawnedModel->flags = 1;
                                spawnedModel->type = 0x48;
                                spawnedModel->subtype = 0;
                                spawnedModel->spawnFlags |= 6;
                                spawnedModel->variant = 0;
                                spawnedModel->position.components.x.parts.units =
                                    self->position.components.x.parts.units;
                                spawnedModel->position.components.y.parts.units =
                                    self->position.components.y.parts.units;
                                spawnedModel->position.components.z.parts.units =
                                    self->position.components.z.parts.units;
                                spawnedModel->rotation.pitch = 0;
                                spawnedModel->rotation.heading = self->rotation.heading;
                                spawnedModel->rotation.roll = 0;
                                spawnedModel->velocity.z = 128;
                                spawnedModel->spawn.settings.spawnSetting = 0x17;
                                spawnedModel->spawn.settings.spawnSetting2 = (NEXT_RANDOM2() & 0xf) + 0x10;
                                spawnedModel->spawn.settings.spawnSetting3 = 7;
                            }
                            self->velocity.z = 512;
                            ++self->subPhase;
                            return;
                        }
                        ENTITY_START_PHASE(self, 3);
                        return;
                    }
                    break;
                case 4:
                    self->velocity.z -= 16;
                    if (self->velocity.z < 0) {
                        self->velocity.z = 0;
                        self->animation = 3;
                        ++self->subPhase;
                    }
                    MoveEntityLocal(self, 0, 0, self->velocity.z);
                    return;
                case 5:
                    if ((ACTOR_ANIMATION_STATUS(self) & ANIMATION_FINISHED) != 0) {
                        data->extra.timer = ((signed char)self->spawn.settings.spawnSetting + 1) * 40;
                        self->position.components.y.parts.units = data->homeY;
                        self->velocity.z = ((signed char)self->spawn.settings.spawnSetting2 << 5) - 512;
                        self->rotation.pitch = 0;
                        ENTITY_START_PHASE(self, 1);
                    }
            }
    }
}
