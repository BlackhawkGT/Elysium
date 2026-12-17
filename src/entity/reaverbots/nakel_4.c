#include "frame_counter.h"
#include "nakel_shot.h"
#include "entity_allocators.h"
#include "entity_model_parts.h"

/* 0x800E9704 */
void Nakel_SpinAndFire(Actor *self)
{
    EntityPosition aimPoint;
    PartPosition target;
    PaddedShortVector home;
    PaddedShortVector playerPoint;
    PaddedShortVector position;
    SceneObject *shot;
    Player *player;
    PartPosition *muzzlePosition;
    uint32_t distance;
    int angle;
    int angleDelta;
    signed char i;
    NakelData *data = (NakelData *)&self->data;
    if ((signed char)self->animationStatus < 0) {
        if (data->status & NAKEL_STUNNED) {
            if (self->phase == 0) {
                if (self->animation == 7) {
                    self->previousAnimation = ANIMATION_NONE;
                }
                self->animation = 7;
            } else {
                if (self->animation == 10) {
                    self->previousAnimation = ANIMATION_NONE;
                }
                self->animation = 10;
            }
        } else if ((signed char)data->timer == 0) {
            if (self->phase == 0) {
                self->animation = 2;
                data->timer = 3;
                self->phase++;
            } else {
                self->animation = 3;
                data->timer = 3;
                self->phase--;
            }
        } else {
            data->timer--;
        }
    }
    if (self->animationEvents & 1) {
        data->countdown--;
        shot = CreateStageObject();
        if (shot != 0) {
            shot->flags = 1;
            shot->type = 0;
            shot->spawnFlags |= 2;
            muzzlePosition = GetModelPartPosition(self, 2);
            shot->position.components.x.parts.units = muzzlePosition->x;
            shot->position.components.y.parts.units = muzzlePosition->y;
            shot->position.components.z.parts.units = muzzlePosition->z;
            SCENE_OBJECT_DATA(shot)->velocity.xy = 0;
            shot->velocity.z = -768;
            aimPoint = g_player.position.coordinates;
            aimPoint.y.parts.units -= 100;
            if (IsOffScreenAndFar(&self->position.coordinates, 0) == 0) {
                shot->rotation.pitch = GetPitchTo(&shot->position.coordinates, &aimPoint) + ANGLE_180;
                shot->rotation.heading = self->rotation.heading;
            } else {
                shot->rotation.pitch = GetPitchTo(&shot->position.coordinates, &aimPoint) +
                                       (int16_t)((NEXT_RANDOM2() & 0x7f) + ANGLE_180) - 63;
                shot->rotation.heading = self->rotation.heading + (NEXT_RANDOM2() & 0x7f) - 63;
            }
            shot->rotation.roll = 0;
            shot->spawn.values.spawnValue = 0x96;
            shot->spawn.settings.spawnSetting3 = g_entityStats[self->type]->attackDamage;
        }
    }
    home.x = self->spawn.values.spawnValue;
    home.z = self->spawn.values.spawnValue2;
    home.y = self->position.components.y.parts.units;
    player = &g_player;
    playerPoint.x = player->position.components.x.parts.units;
    playerPoint.y = player->position.components.y.parts.units;
    playerPoint.z = player->position.components.z.parts.units;
    distance = GetDistanceXZShort(&playerPoint.x, &home.x);
    if ((signed char)data->countdown != 0 && distance <= 3000) {
        angle = GetHeadingTo(&player->position.coordinates, &self->position.coordinates);
        TurnEntityToward((struct EntityBody *)self, angle, 64);
        if (data->status & NAKEL_SPINNING) {
            target = player->partPositions[1];
            angle = GetPitchToShort(&GetModelPartPosition(self, 2)->x, &target.x) + ANGLE_180;
            angleDelta = ShortestAngleDelta12(self->moveHeading, angle);
            if (angleDelta + 32 > 64) {
                if (angleDelta > 0) {
                    self->moveHeading += 32;
                } else {
                    self->moveHeading -= 32;
                }
            } else {
                self->moveHeading = angle;
            }
            angle = ShortestAngleDelta12(0, self->moveHeading);
            if (angle > ANGLE_45) {
                self->moveHeading = ANGLE_45;
            } else if (angle < -ANGLE_45) {
                self->moveHeading = -ANGLE_45;
            }
        }
        if (!(g_frameCounter & 7)) {
            position.x = self->position.components.x.parts.units;
            position.y = self->position.components.y.parts.units;
            position.z = self->position.components.z.parts.units;
            SpawnFlameTrail((EntityBody *)self, 1, &position.x);
        }
    } else if ((signed char)self->animationStatus < 0) {
        self->step = 3;
        self->headPitchData.stepChanged = 1;
        if (data->status & NAKEL_STUNNED) {
            if (self->animation == 7)
                self->animation = 8;
            else
                self->animation = 11;
        } else {
            self->animation = 4;
        }
        self->phase = 0;
        data->status = (data->status | NAKEL_EXPOSED) ^ 0x82;
        self->moveHeading = 0;
        data->timer = 5;
        for (i = 8; i < 11; i++) {
            self->parts[i].display &= ~PART_HIDDEN;
        }
    }
}
