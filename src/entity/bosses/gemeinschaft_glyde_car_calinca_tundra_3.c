#include "engurbot_glyde_car.h"
#include "entity.h"
#include "entity_views.h"
#include "fixed_point.h"
#include "flag_names.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "menu_data.h"
#include "minimap_runtime_state.h"
#include "model_part_transform_views.h"
#include "player_position_words.h"
#include "player_views.h"
#include "random.h"
#include "scalar_types.h"
#include "scene_data.h"
#include "sera.h"
#include "servbot_mole.h"
#include "stage_data.h"
#include "world_functions.h"
#include "sound_names.h"
#include "audio_functions.h"
#include "entity_allocators.h"
void GemeinschaftGlydeCar_CalincaTundra_AimPart5AtPlayer();
void GemeinschaftGlydeCar_SpawnBeam();


/* 0x800F30C4 */
void GemeinschaftGlydeCar_CalincaTundra_ChargeAndSweepBeam(Actor *self)
{
    GemeinschaftGlydeCarParts *parts;
    GemeinschaftGlydeCarData *data;
    Unit *glow;
    short heading;
    struct {
        short localMuzzle[4];
        short muzzle[4];
    } points;
    data = (GemeinschaftGlydeCarData *)&self->data;
    parts = data->parts;
    switch (self->subPhase) {
        case 0:
            if (!(data->statusData.status & GEMEINSCHAFT_GLYDE_CAR_DESTROYED)) {
                GemeinschaftGlydeCar_CalincaTundra_AimPart5AtPlayer(self);
            }
            heading = self->rotation.heading;
            self->rotation.heading += data->gunHeading;
            data->gunAim = data->gunHeading;
            if ((signed char)IsInFacingArc((struct EntityBody *)self, &g_player.position.coordinates, 256)) {
                self->subPhase++;
                parts->gunSwing = 0;
                parts->gunSwingSpeed = 0;
                glow = CreateStageUnit();
                if (glow != 0) {
                    glow->spawnFlags |= SPAWN_LATE_UPDATE;
                    glow->flags = 1;
                    glow->type = 0x1b;
                    glow->variant = 1;
                    glow->subtype = 0;
                    glow->statsRow = 0;
                    glow->engineFlags |= ENGINE_KEEP_ON_AREA_CHANGE;
                    points.localMuzzle[0] = 256;
                    points.localMuzzle[1] = 0;
                    points.localMuzzle[2] = 0;
                    TransformPointByModelPart(self, 5, points.localMuzzle, points.muzzle);
                    glow->position.x = points.muzzle[0];
                    glow->position.y = points.muzzle[1];
                    glow->position.z = points.muzzle[2];
                    *(signed char *)&glow->spawn.settings.spawnSetting = 0xa0;
                    glow->spawn.settings.spawnSetting3 = 2;
                    data->muzzleGlow = glow;
                    *(signed char *)&self->spawn.settings.spawnSetting4 = 150;
                    if (!(data->statusData.status & GEMEINSCHAFT_GLYDE_CAR_DESTROYED)) {
                        PlaySoundAtShortPosition(SOUND_GLYDE_CAR_CANNON_CHARGE, &glow->position.x);
                    }
                }
            }
            self->rotation.heading = heading;
            break;
        case 1:
            if (!(data->statusData.status & GEMEINSCHAFT_GLYDE_CAR_DESTROYED)) {
                GemeinschaftGlydeCar_CalincaTundra_AimPart5AtPlayer(self);
                if (*(signed char *)&self->spawn.settings.spawnSetting4 == 0) {
                    GemeinschaftGlydeCar_SpawnBeam(self);
                    self->subPhase++;
                    self->spawn.settings.spawnSetting4 = 90;
                } else {
                    self->spawn.settings.spawnSetting4--;
                }
            }
            data->gunAim = data->gunHeading;
            points.localMuzzle[0] = 256;
            points.localMuzzle[1] = 0;
            points.localMuzzle[2] = 0;
            TransformPointByModelPart(self, 5, points.localMuzzle, points.muzzle);
            data->muzzleGlow->position.x = points.muzzle[0];
            data->muzzleGlow->position.y = points.muzzle[1];
            data->muzzleGlow->position.z = points.muzzle[2];
            break;
        case 2:
            if (*(signed char *)&self->spawn.settings.spawnSetting4 == 0) {
                self->subPhase++;
                break;
            }
            data->beam->rotation.heading = self->rotation.heading + data->gunHeading;
            data->gunAim = data->beam->rotation.heading - self->rotation.heading;
            points.localMuzzle[0] = 256;
            points.localMuzzle[1] = 0;
            points.localMuzzle[2] = 0;
            TransformPointByModelPart(self, 5, points.localMuzzle, points.muzzle);
            data->muzzleGlow->position.x = points.muzzle[0];
            data->muzzleGlow->position.y = points.muzzle[1];
            data->muzzleGlow->position.z = points.muzzle[2];
            points.localMuzzle[0] = 256;
            points.localMuzzle[1] = 0;
            points.localMuzzle[2] = 0;
            TransformPointByModelPart(self, 5, points.localMuzzle, points.muzzle);
            data->beam->position.components.x.value = points.muzzle[0] << 16;
            data->beam->position.components.y.value = points.muzzle[1] << 16;
            data->beam->position.components.z.value = points.muzzle[2] << 16;
            self->spawn.settings.spawnSetting4--;
            break;
        case 3:
            if (!(data->statusData.status & GEMEINSCHAFT_GLYDE_CAR_DESTROYED)) {
                if (parts->gunSwing < 32) {
                    if (parts->gunSwingSpeed < 6144) {
                        parts->gunSwingSpeed += 896;
                    } else {
                        parts->gunSwingSpeed = 6144;
                    }
                    parts->gunSwing += parts->gunSwingSpeed >> 8;
                } else {
                    self->subPhase++;
                    NEXT_RANDOM2();
                    g_glydeCarVoiceRoll = g_randomSeed;
                    if ((g_glydeCarVoiceRoll & 3) == 0) {
                        PlaySoundPanned(g_glydeCarSweepVoices[(g_glydeCarVoiceRoll >> 2) & 3], 0, 0);
                    }
                }
                GemeinschaftGlydeCar_CalincaTundra_AimPart5AtPlayer(self);
                data->beam->rotation.heading = self->rotation.heading + data->gunHeading + parts->gunSwing;
                data->gunAim = data->beam->rotation.heading - self->rotation.heading;
            }
            points.localMuzzle[0] = 256;
            points.localMuzzle[1] = 0;
            points.localMuzzle[2] = 0;
            TransformPointByModelPart(self, 5, points.localMuzzle, points.muzzle);
            data->muzzleGlow->position.x = points.muzzle[0];
            data->muzzleGlow->position.y = points.muzzle[1];
            data->muzzleGlow->position.z = points.muzzle[2];
            points.localMuzzle[0] = 256;
            points.localMuzzle[1] = 0;
            points.localMuzzle[2] = 0;
            TransformPointByModelPart(self, 5, points.localMuzzle, points.muzzle);
            data->beam->position.components.x.value = points.muzzle[0] << 16;
            data->beam->position.components.y.value = points.muzzle[1] << 16;
            data->beam->position.components.z.value = points.muzzle[2] << 16;
            if (!(data->statusData.status & GEMEINSCHAFT_GLYDE_CAR_DESTROYED) && data->beam->state != 2) {
                PlaySoundAt(SOUND_EXTENDING_BEAM, &data->beam->position.coordinates);
            }
            data->statusData.status &= ~GEMEINSCHAFT_GLYDE_CAR_CANNON_FIRING;
            break;
        case 4:
            if (!(data->statusData.status & GEMEINSCHAFT_GLYDE_CAR_DESTROYED)) {
                if (parts->gunSwingSpeed > 0) {
                    parts->gunSwingSpeed -= 192;
                } else {
                    self->subPhase++;
                    parts->gunSwingSpeed = 0;
                }
                parts->gunSwing += parts->gunSwingSpeed >> 8;
                GemeinschaftGlydeCar_CalincaTundra_AimPart5AtPlayer(self);
                data->beam->rotation.heading = self->rotation.heading + data->gunHeading + parts->gunSwing;
                data->gunAim = data->beam->rotation.heading - self->rotation.heading;
            }
            points.localMuzzle[0] = 256;
            points.localMuzzle[1] = 0;
            points.localMuzzle[2] = 0;
            TransformPointByModelPart(self, 5, points.localMuzzle, points.muzzle);
            data->muzzleGlow->position.x = points.muzzle[0];
            data->muzzleGlow->position.y = points.muzzle[1];
            data->muzzleGlow->position.z = points.muzzle[2];
            points.localMuzzle[0] = 256;
            points.localMuzzle[1] = 0;
            points.localMuzzle[2] = 0;
            TransformPointByModelPart(self, 5, points.localMuzzle, points.muzzle);
            data->beam->position.components.x.value = points.muzzle[0] << 16;
            data->beam->position.components.y.value = points.muzzle[1] << 16;
            data->beam->position.components.z.value = points.muzzle[2] << 16;
            if (!(data->statusData.status & GEMEINSCHAFT_GLYDE_CAR_DESTROYED) && data->beam->state != 2) {
                PlaySoundAt(SOUND_EXTENDING_BEAM, &data->beam->position.coordinates);
            }
            if (!(data->statusData.status & GEMEINSCHAFT_GLYDE_CAR_CANNON_FIRING)) {
                parts->burstCount = 0;
            }
            data->statusData.status |= GEMEINSCHAFT_GLYDE_CAR_CANNON_FIRING;
            break;
        case 5:
            if (!(data->statusData.status & GEMEINSCHAFT_GLYDE_CAR_DESTROYED)) {
                if (parts->gunSwing > -32) {
                    if (parts->gunSwingSpeed < 6144) {
                        parts->gunSwingSpeed += 896;
                    } else {
                        parts->gunSwingSpeed = 6144;
                    }
                    parts->gunSwing -= parts->gunSwingSpeed >> 8;
                } else {
                    self->subPhase++;
                    self->spawn.settings.spawnSetting4 = 20;
                    NEXT_RANDOM2();
                    g_glydeCarVoiceRoll = g_randomSeed;
                    if ((g_glydeCarVoiceRoll & 3) == 0) {
                        PlaySoundPanned(g_glydeCarSweepVoices[(g_glydeCarVoiceRoll >> 2) & 3], 0, 0);
                    }
                }
                GemeinschaftGlydeCar_CalincaTundra_AimPart5AtPlayer(self);
                data->beam->rotation.heading = self->rotation.heading + data->gunHeading + parts->gunSwing;
                data->gunAim = data->beam->rotation.heading - self->rotation.heading;
            }
            points.localMuzzle[0] = 256;
            points.localMuzzle[1] = 0;
            points.localMuzzle[2] = 0;
            TransformPointByModelPart(self, 5, points.localMuzzle, points.muzzle);
            data->muzzleGlow->position.x = points.muzzle[0];
            data->muzzleGlow->position.y = points.muzzle[1];
            data->muzzleGlow->position.z = points.muzzle[2];
            points.localMuzzle[0] = 256;
            points.localMuzzle[1] = 0;
            points.localMuzzle[2] = 0;
            TransformPointByModelPart(self, 5, points.localMuzzle, points.muzzle);
            data->beam->position.components.x.value = points.muzzle[0] << 16;
            data->beam->position.components.y.value = points.muzzle[1] << 16;
            data->beam->position.components.z.value = points.muzzle[2] << 16;
            if (!(data->statusData.status & GEMEINSCHAFT_GLYDE_CAR_DESTROYED) && data->beam->state != 2) {
                PlaySoundAt(SOUND_EXTENDING_BEAM, &data->beam->position.coordinates);
            }
            data->statusData.status &= ~GEMEINSCHAFT_GLYDE_CAR_CANNON_FIRING;
            break;
        case 6:
            if (!(data->statusData.status & GEMEINSCHAFT_GLYDE_CAR_DESTROYED)) {
                if (parts->gunSwingSpeed > 0) {
                    parts->gunSwingSpeed -= 192;
                } else {
                    self->subPhase = 3;
                    parts->gunSwingSpeed = 0;
                }
                parts->gunSwing -= parts->gunSwingSpeed >> 8;
                GemeinschaftGlydeCar_CalincaTundra_AimPart5AtPlayer(self);
                data->beam->rotation.heading = self->rotation.heading + data->gunHeading + parts->gunSwing;
                data->gunAim = data->beam->rotation.heading - self->rotation.heading;
            }
            points.localMuzzle[0] = 256;
            points.localMuzzle[1] = 0;
            points.localMuzzle[2] = 0;
            TransformPointByModelPart(self, 5, points.localMuzzle, points.muzzle);
            data->muzzleGlow->position.x = points.muzzle[0];
            data->muzzleGlow->position.y = points.muzzle[1];
            data->muzzleGlow->position.z = points.muzzle[2];
            points.localMuzzle[0] = 256;
            points.localMuzzle[1] = 0;
            points.localMuzzle[2] = 0;
            TransformPointByModelPart(self, 5, points.localMuzzle, points.muzzle);
            data->beam->position.components.x.value = points.muzzle[0] << 16;
            data->beam->position.components.y.value = points.muzzle[1] << 16;
            data->beam->position.components.z.value = points.muzzle[2] << 16;
            if (!(data->statusData.status & GEMEINSCHAFT_GLYDE_CAR_DESTROYED) && data->beam->state != 2) {
                PlaySoundAt(SOUND_EXTENDING_BEAM, &data->beam->position.coordinates);
            }
            if (!(data->statusData.status & GEMEINSCHAFT_GLYDE_CAR_CANNON_FIRING)) {
                parts->burstCount = 0;
            }
            data->statusData.status |= GEMEINSCHAFT_GLYDE_CAR_CANNON_FIRING;
            break;
    }
}

uint32_t g_glydeCarSweepVoices[4] = { 0x271, 0x272, 0x273, 0x274 };
