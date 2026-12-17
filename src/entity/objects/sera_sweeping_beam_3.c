#include "frame_counter.h"
#include "game_functions.h"
#include "struct_copies.h"
#include "world_functions.h"
#include "weapon_functions.h"
#include "player_views.h"
#include "player_record.h"
#include "model_state_views.h"
#include "effects_small.h"
#include "scene_objects.h"
#include "scalar_types.h"
#include "geetz_wingtip_trail_work.h"
#include "game_macros.h"
#include "game_globals.h"
#include "flag_names.h"
#include "fixed_point.h"
#include "event_scene.h"
#include "entity_views.h"
#include "entity.h"
#include "drill_bon.h"
#include "common_unit_work.h"
#include "angles.h"
#include "scene_entity_functions.h"
#include "sera_sweeping_beam.h"
#include "player.h"
#include "entity_stats.h"
#include "player_struct.h"
#include "math_macros.h"
#include "sound_names.h"
#include "entity_allocators.h"
#include "entity_animation_functions.h"

/* All 3 state functions get the same child ring data. */
/* 0x800F2314 */
int SeraSweepingBeam_SpawnChildRing(SceneObject *self, SeraChildRingData *data)
{
    int i;
    SceneObject *segment;
    LongVector fromPlayer;
    EntityPosition target;
    Player *player;
    if (self->variant == 0) {
        for (i = 0; i < 24; i++) {
            segment = CreateStageObject();
            if (segment != 0) {
                segment->flags = 1;
                segment->type = 0x2b;
                segment->subtype = 0;
                segment->variant = i + 1;
                segment->spawnFlags |= 2;
                segment->rotation.roll = (i * 4096) / 24;
                data->children[i] = segment;
            } else {
                data->children[i] = 0;
            }
        }
        data->owner = self->spawn.owner;
        AttachSeraSweepingBeamToModelPart(self, data);
        player = &g_player;
        target.x.value = player->position.coordinates.x.value;
        target.y.value = 0;
        target.z.value = player->position.coordinates.z.value;
        self->rotation.pitch = (GetPitchTo(&self->position.coordinates, &target) - 2016) & ANGLE_MASK;
        self->rotation.heading = data->owner->rotation.heading;
        self->rotation.roll = 0;
        self->collisionShape = &g_seraSweepingBeamSpawnChildRingCollisionShape;
        self->entityCollision = 0;
        data->collision.flags = 0;
        fromPlayer = RotateVectorYXZ(&self->rotation, 0, 0, -79872);
        target.x.value = player->position.coordinates.x.value + fromPlayer.x;
        target.y.value = player->position.coordinates.y.value + fromPlayer.y;
        target.z.value = player->position.coordinates.z.value + fromPlayer.z;
        self->spawn.settings.spawnSetting4 =
            StartLoopingSoundAt(SOUND_SERA_SWEEPING_BEAM, (const EntityPosition *)&target, 0);
        self->state++;
        return 0;
    }
    if (AttachEntityModelDefault(self) != 0) {
        SetSecondaryMotionModeBits(self, 1, 1);
        self->scale.x = 1024;
        self->scale.y = 1024;
        self->scale.z = 1024;
        self->tint = ENTITY_TINT_HALF;
        self->state++;
    }
    return 2;
}

/* 0x800F292C */
int SeraSweepingBeam_TestBeamAgainstEntities(SceneObject *self, SeraChildRingData *beam)
{
    if (--beam->count != 0) {
        LongVector step;
        EntityPosition start;
        EntityPosition end;
        int i;
        int value;
        int visibleMask;
        SceneObject *segment;
        start = self->position.coordinates;
        step = RotateVectorYXZ(&self->rotation, 0, 0, -3328);
        value = g_frameCounter & 3;
        i = 0;
        start.x.value += (step.x * value) >> 2;
        start.y.value += (step.y * value) >> 2;
        start.z.value += (step.z * value) >> 2;
        visibleMask = ~ENTITY_VISIBLE;
        value = GetEntityCollisionGroup(self->index);
        for (; i < 24; i++) {
            segment = beam->children[i];
            if (segment != 0) {
                end.x.value = start.x.value + step.x;
                end.y.value = start.y.value + step.y;
                end.z.value = start.z.value + step.z;
                if (TestLineMapCollision(&end, &start, self->collisionShape, value) < 0) {
                    int j;
                    for (j = i; j < 24; j++) {
                        beam->children[j]->flags &= visibleMask;
                    }
                    break;
                }
                segment->flags |= ENTITY_VISIBLE;
                segment->position.coordinates = end;
                segment->rotation.pitch = self->rotation.pitch;
                segment->rotation.heading = self->rotation.heading;
                segment->rotation.roll += 80;
                segment->scale.x = beam->count << 7;
                segment->scale.y = beam->count << 7;
                start = end;
            }
        }
        return 0;
    }
    return 1;
}

/* 0x800F2508 */
int SeraSweepingBeam_SweepBeamTowardPlayer(SceneObject *self, SeraChildRingData *beam)
{
    LongVector step;
    EntityPosition start;
    EntityPosition end;
    short capsuleStart[3];
    short capsuleEnd[3];
    int value, i, j, collision;
    short pitch, pitchToPlayer;
    EntityBody *segment;
    EntityBody *owner;
    if (self->variant != 0) {
        return 2;
    }
    AttachSeraSweepingBeamToModelPart(self, beam);
    start = self->position.coordinates;
    end.x.value = g_player.position.components.x.value;
    end.y.value = 0;
    end.z.value = g_player.position.components.z.value;
    self->rotation.pitch--;
    pitch = self->rotation.pitch & ANGLE_MASK;
    pitchToPlayer = (GetPitchTo(&start, &end) - ANGLE_180) & ANGLE_MASK;
    if ((ABS(ShortestAngleDelta12(pitch, pitchToPlayer)) > 64 && *(signed char *)&g_player.airborne == 0) ||
        beam->owner->subPhase == 0) {
        owner = beam->owner;
        if (owner->subPhase != 0) {
            owner->subPhase = 3;
        }
        beam->count = 8;
        self->state++;
    }
    self->rotation.heading = beam->owner->rotation.heading;
    step = RotateVectorYXZ(&self->rotation, 0, 0, -3328);
    /* value holds the frame's quarter step, then the collision group. */
    value = g_frameCounter & 3;
    start.x.value += step.x * value >> 2;
    start.y.value += step.y * value >> 2;
    start.z.value += step.z * value >> 2;
    value = GetEntityCollisionGroup(self->index);
    for (i = 0; i < 24; i++) {
        segment = (EntityBody *)beam->children[i];
        if (segment != 0) {
            end.x.value = start.x.value + step.x;
            end.y.value = start.y.value + step.y;
            end.z.value = start.z.value + step.z;
            collision = TestLineMapCollision(&end, &start, self->collisionShape, value);
            if (collision < 0) {
                Model *blast;
                for (j = i; j < 24; j++) {
                    *(signed char *)&beam->children[j]->flags &= ~ENTITY_VISIBLE;
                }
                blast = CreateStageModel();
                if (blast != 0) {
                    blast->flags = 1;
                    blast->type = 0x61;
                    blast->subtype = 0;
                    blast->variant = 0;
                    blast->spawnFlags |= 6;
                    blast->position.components.x.value = end.x.value;
                    blast->position.components.y.value = 0;
                    blast->position.components.z.value = end.z.value;
                }
                break;
            }
            segment->flags |= ENTITY_VISIBLE;
            segment->position.coordinates = end;
            segment->rotation.pitch = self->rotation.pitch;
            segment->rotation.heading = self->rotation.heading;
            segment->rotation.roll += 80;
            capsuleStart[0] = (step.x >> 18) + start.x.parts.units;
            capsuleStart[1] = (step.y >> 18) + start.y.parts.units;
            capsuleStart[2] = (step.z >> 18) + start.z.parts.units;
            capsuleEnd[0] = end.x.parts.units;
            capsuleEnd[1] = end.y.parts.units;
            capsuleEnd[2] = end.z.parts.units;
            AddHitCapsule(capsuleStart, 16, capsuleEnd, 16, &beam->collision, (self->index << 24) | 0x601000,
                          g_entityStats[beam->owner->type]->attackDamage | HIT_ATTACK);
            start = end;
        }
    }
    MoveLoopingSound((signed char)self->spawn.settings.spawnSetting4, &end, 0);
    return 0;
}
