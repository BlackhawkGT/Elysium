#include "angles.h"
#include "collision_angles.h"
#include "dialogue_event.h"
#include "entity.h"
#include "entity_allocators.h"
#include "flag_names.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "gpu_primitives.h"
#include "libgpu.h"
#include "map_render_state.h"
#include "map_tile_work.h"
#include "message_ids.h"
#include "models_props.h"
#include "packet_tags.h"
#include "random.h"
#include "sky_effects.h"
#include "sound_names.h"
#include "stage_prop_functions.h"
#include "struct_copies.h"
#include "world_functions.h"
#include "yosyonke_lift_functions.h"
#include "yosyonke_prop_drawing.h"
#include "yosyonke_prop_states.h"
#include <INLINE_C.H>
#include "stage_props_tables.h"
#include "entity_dispatch.h"

extern ModelFunc g_yosyonkeCityPropsStates[];

/* 0x800EBDC0 */
void YosyonkeCityProps_UpdateKickedObject(Model *self)
{
    HeadingVector vector;
    EntityPosition *position = &self->position.coordinates;
    PropData *data = PROP_DATA(self);
    Player *player = &g_player;
    int value;
    int collision;
    self->previousPosition = self->position.coordinates;
    SAVE_PREVIOUS_FACING(self);
    self->tint = ENTITY_TINT_NORMAL;
    value = GetHeadingTo(position, &player->position.coordinates);
    data->kickHeadingData.soundTimer = value;
    if ((short)value >= ANGLE_180) {
        data->kickHeadingData.soundTimer = value - ANGLE_360;
    }
    switch (self->step) {
        case 0:
            if (data->liftFlagsData.propFlags & 1) {
                PlaySoundAt(SOUND_YOSYONKE_KICKED_PROP_HIT, position);
                AdjustReputation(-8);
                data->liftFlagsData.propFlags |= 2;
                data->riderHeightData.timer = 10;
                data->unitData.heading = player->rotation.heading;
                self->velocity.y = 32;
                self->velocity.z = 1024;
                if (g_cameraState.lookPitch > 0) {
                    self->velocity.y -= g_cameraState.lookPitch;
                }
                self->acceleration.z = -8;
                self->step = 1;
            }
            break;
        case 1:
            if (--data->riderHeightData.timer == 0) {
                data->liftFlagsData.propFlags &= ~1;
                self->step = 0;
            }
            break;
    }
    self->velocity.y += self->acceleration.y;
    self->velocity.z += self->acceleration.z;
    if (self->velocity.z < 0) {
        self->velocity.z = 0;
        self->acceleration.z = 0;
        if (data->liftFlagsData.propFlags & 2) {
            data->liftFlagsData.propFlags &= ~2;
        }
    }
    MovePositionAtHeading(&self->position.coordinates, data->unitData.heading, 0, -self->velocity.y, -self->velocity.z);
    if (TestEntityMapCollision(self) < 0) {
        collision = MoveEntityWithMapCollision((EntityBody *)self);
        if (collision & COLLISION_WALL) {
            PlaySoundAt(SOUND_YOSYONKE_KICKED_PROP_HIT, &self->position.coordinates);
            AdjustReputation(-8);
            vector.angles.pitch = 0;
            vector.angles.heading = data->unitData.heading;
            vector.angles.roll = 0;
            ReflectAnglesOnCollision(&vector.angles, collision);
            data->unitData.heading = vector.angles.heading;
        }
        if (collision & COLLISION_FLOOR) {
            self->velocity.y = -self->velocity.y;
        }
    }
    value = GetEntityFloorHeight((EntityBody *)self);
    if (self->position.components.y.parts.units < value - 24) {
        self->acceleration.y = -32;
    } else {
        self->velocity.y = 0;
        self->acceleration.y = 0;
    }
    if (self->entityCollision != 0) {
        if (data->liftFlagsData.propFlags & 2) {
            PlaySoundAt(SOUND_YOSYONKE_KICKED_PROP_HIT, &self->position.coordinates);
            AdjustReputation(-8);
        }
        if (self->entityCollision & (COLLISION_FLOOR | COLLISION_CEILING)) {
            self->entityCollision &= 0xf0ff;
        }
        vector.angles.pitch = 0;
        vector.angles.heading = data->unitData.heading;
        vector.angles.roll = 0;
        ReflectAnglesBySideFlags(&vector.angles, self->entityCollision);
        data->unitData.heading = vector.angles.heading;
    } else {
        QueueCollisionBody(self);
    }
    self->entityCollision = 0;
    value = data->hit.flags;
    if (value & 0x80000) {
        data->liftFlagsData.propFlags |= 1;
    }
    if (TryPlayerLiftEntity(self, 0) != 0) {
        data->liftFlagsData.propFlags |= 4;
    }
    data->hit.flags = 0;
    data->hit.x = self->previousPosition.x.parts.units;
    data->hit.z = self->previousPosition.z.parts.units;
    vector.point.x = self->position.components.x.parts.units;
    vector.point.y = self->position.components.y.parts.units;
    vector.point.z = self->position.components.z.parts.units;
    AddHitSphere(&vector.point.x, &data->hit, (self->index << 24) | (HIT_NO_LOCK_ON | 0x40000c), HIT_BODY);
}

#define vertexBuffer (*(PaddedShortVector(*)[3])FAST_MEMORY(0x1F8000E8))

#define screenPointBuffer (*(uint32_t(*)[12])FAST_MEMORY(0x1F800100))

/* 0x800EC180 */
void YosyonkeCityProps_HoldWhileLifted(Model *self)
{
    int liftedEntityRelease;
    LongVector launch;
    PropData *data = PROP_DATA(self);
    PlaceLiftedEntity((EntityBody *)self, 0, -16, 0);
    liftedEntityRelease = GetLiftedEntityRelease(self);
    if (liftedEntityRelease != 0) {
        BuildOrientationFromVector(&launch, 0, 256, 768);
        data->unitData.heading = self->rotation.heading;
        self->velocity.x = 0;
        self->velocity.y = launch.y;
        self->velocity.z = launch.z;
        self->acceleration.y = -32;
        self->acceleration.z = -8;
        SetEntityPrevPositionToPlayer((EntityBody *)self);
        data->liftFlagsData.propFlags = (data->liftFlagsData.propFlags & ~4) | 2;
        YosyonkeCityProps_UpdateKickedObject(self);
    }
}

/* 0x800EC22C */
void YosyonkeCityProps_Draw(Model *self)
{
    PaddedShortVector *vertices;
    LineSegment *stroke;
    uint32_t *screenPoints;
    uint32_t *packet;
    uint32_t *ot;
    uint32_t *colors;
    uint8_t *corners;
    int depth;
    int fadeLevel;
    int i;
    int j;
    short thicknessYZ;
    short midX;
    short midY;
    int facing;
    short x;
    short y;
    short z;
    short thicknessXY;
    vertices = vertexBuffer;
    screenPoints = screenPointBuffer;
    QueueCollisionProbe(self, 1, -1, 0);
    gte_SetRotMatrix(&g_viewMatrix);
    gte_SetTransVector(g_mapViewTranslation);
    vertices[0].x = self->position.components.x.parts.units;
    vertices[0].y = self->position.components.y.parts.units - 1024;
    vertices[0].z = self->position.components.z.parts.units;
    gte_ldv0(vertices);
    gte_rtps();
    gte_stszotz(&depth);
    if (depth > g_drawDistance || depth < 16) {
        return;
    }
    fadeLevel = g_mapFogLevels[depth >> 7];
    /* Far away, each stroke is drawn as a thin line. */
    if (depth > 416) {
        for (i = 0; i < 22; i++) {
            colors = g_yosyonkeCityPropFogColors[fadeLevel];
            stroke = &g_yosyonkeCityPropStrokes[i];
            x = self->position.components.x.parts.units;
            y = self->position.components.y.parts.units - 1024;
            z = self->position.components.z.parts.units;
            midX = (stroke->x0 + stroke->x1) >> 1;
            midY = (stroke->y0 + stroke->y1) >> 1;
            vertices[0].x = x + stroke->x0;
            vertices[0].y = y + stroke->y0;
            vertices[0].z = z;
            vertices[1].x = x + midX;
            vertices[1].y = y + midY;
            vertices[1].z = z;
            vertices[2].x = x + stroke->x1;
            vertices[2].y = y + stroke->y1;
            vertices[2].z = z;
            gte_ldv3c(vertices);
            gte_rtpt();
            gte_stsxy3c(screenPoints);
            gte_stszotz(&depth);
            packet = g_nextPacket;
            g_nextPacket += 8;
            ot = g_orderingTable + depth;
            /* A gouraud polyline through the stroke's three points, ended by 0x55555555. */
            packet[0] = *ot | 0x7000000;
            CopyScreenPoint(&packet[2], &screenPoints[0]); /* frame interpolation */
            CopyScreenPoint(&packet[4], &screenPoints[1]); /* frame interpolation */
            CopyScreenPoint(&packet[6], &screenPoints[2]); /* frame interpolation */
            packet[1] = colors[0] | 0x58000000;
            packet[3] = colors[1];
            packet[5] = colors[2];
            packet[7] = 0x55555555;
            *ot = PACKET_ADDRESS(packet);
            if (fadeLevel != 0) {
                /* Fogged lines are semi-transparent; the draw-mode packet queued ahead picks the blend mode. */
                packet[1] |= 0x2000000;
                packet = g_nextPacket;
                g_nextPacket += 2;
                setDrawTPage(packet, 0, 1, 0);
                addPrims(g_orderingTable + depth, packet, packet);
            }
        }
        return;
    }
    /* Close up, each stroke becomes a bar of 8 faces. Strokes 0-7 are thickened in x and y, the rest in y and z. */
    thicknessXY = 4;
    thicknessYZ = 0;
    for (i = 0; i < 22; i++) {
        if (i == 8) {
            thicknessXY = 0;
            thicknessYZ = 4;
        }
        stroke = &g_yosyonkeCityPropStrokes[i];
        x = self->position.components.x.parts.units;
        y = self->position.components.y.parts.units - 1024;
        z = self->position.components.z.parts.units;
        midX = (stroke->x0 + stroke->x1) >> 1;
        midY = (stroke->y0 + stroke->y1) >> 1;
        vertices[0].x = thicknessXY + (x + stroke->x0);
        vertices[0].y = thicknessYZ + (y + stroke->y0);
        vertices[0].z = z;
        vertices[1].x = x + stroke->x0;
        vertices[1].y = y + stroke->y0 - thicknessXY;
        vertices[1].z = z - thicknessYZ;
        vertices[2].x = x + stroke->x0 - thicknessXY;
        vertices[2].y = y + stroke->y0 - thicknessYZ;
        vertices[2].z = z;
        gte_ldv3c(vertices);
        gte_rtpt();
        vertices[0].x = x + stroke->x0;
        vertices[0].y = thicknessXY + (y + stroke->y0);
        vertices[0].z = z + thicknessYZ;
        gte_stsxy3c(screenPoints);
        vertices[1].x = thicknessXY + (x + midX);
        vertices[1].y = thicknessYZ + (y + midY);
        vertices[1].z = z;
        vertices[2].x = x + midX;
        vertices[2].y = y + midY - thicknessXY;
        vertices[2].z = z - thicknessYZ;
        gte_ldv3c(vertices);
        gte_rtpt();
        vertices[0].x = x + midX - thicknessXY;
        vertices[0].y = y + midY - thicknessYZ;
        vertices[0].z = z;
        gte_stsxy3c(screenPoints + 3);
        vertices[1].x = x + midX;
        vertices[1].y = thicknessXY + (y + midY);
        vertices[1].z = thicknessYZ + z;
        vertices[2].x = thicknessXY + (x + stroke->x1);
        vertices[2].y = thicknessYZ + (y + stroke->y1);
        vertices[2].z = z;
        gte_ldv3c(vertices);
        gte_rtpt();
        vertices[0].x = x + stroke->x1;
        vertices[0].y = y + stroke->y1 - thicknessXY;
        vertices[0].z = z - thicknessYZ;
        gte_stsxy3c(screenPoints + 6);
        vertices[1].x = x + stroke->x1 - thicknessXY;
        vertices[1].y = y + stroke->y1 - thicknessYZ;
        vertices[1].z = z;
        vertices[2].x = x + stroke->x1;
        vertices[2].y = thicknessXY + (y + stroke->y1);
        vertices[2].z = thicknessYZ + z;
        gte_ldv3c(vertices);
        gte_rtpt();
        vertices[0].x = x + midX;
        vertices[0].y = y + midY;
        vertices[0].z = z;
        gte_stsxy3c(screenPoints + 9);
        gte_ldv0(vertices);
        gte_rtps();
        gte_stszotz(&depth);
        for (j = 0; j < 8; j++) {
            corners = g_yosyonkeCityPropBarFaces[j];
            gte_ldsxy3(screenPoints[corners[0]], screenPoints[corners[1]], screenPoints[corners[2]]);
            gte_nclip();
            gte_stopz(&facing);
            if (facing > 0 && depth > 0) {
                packet = g_nextPacket;
                g_nextPacket += 9;
                ot = g_orderingTable + depth;
                /* A gouraud quad. */
                packet[0] = *ot | 0x8000000;
                CopyScreenPoint(&packet[2], &screenPoints[corners[0]]); /* frame interpolation */
                CopyScreenPoint(&packet[4], &screenPoints[corners[1]]); /* frame interpolation */
                CopyScreenPoint(&packet[6], &screenPoints[corners[2]]); /* frame interpolation */
                CopyScreenPoint(&packet[8], &screenPoints[corners[3]]); /* frame interpolation */
                packet[1] = GPU_GOURAUD_QUAD_COLOR | YOSYONKE_PROP_BASE_COLOR;
                packet[3] = YOSYONKE_PROP_BASE_COLOR;
                packet[5] = YOSYONKE_PROP_LIGHT_COLOR;
                packet[7] = YOSYONKE_PROP_LIGHT_COLOR;
                *ot = PACKET_ADDRESS(packet);
            }
        }
    }
}

/* 0x800EBD7C */
void YosyonkeCityProps_RunLiftState(Model *self)
{
    if (!(PROP_DATA(self)->liftFlagsData.propFlags & 4)) {
        YosyonkeCityProps_UpdateKickedObject(self);
        return;
    }
    YosyonkeCityProps_HoldWhileLifted(self);
}

/* 0x800EBB88 */
void YosyonkeCityProps_RunVariant(Model *self)
{
    uint8_t kind;
    kind = self->variant;
    switch (kind) {
        case 0:
            YosyonkeCityProps_ReactToHit(self);
            break;
        case 1:
            YosyonkeCityProps_RunLiftState(self);
            break;
        case 2:
        case 3:
            break;
        case 4:
            YosyonkeCityProps_Draw(self);
            break;
        case 5:
            YosyonkeCityProps_Examine(self);
            break;
    }
}

/* 0x800ECB6C */
void YosyonkeCityProps_SpawnPropBelow(Model *self)
{
    Model *prop;
    prop = CreateStageModel();
    if (prop != 0) {
        prop->flags = 3;
        prop->spawnFlags |= 2;
        prop->type = 1;
        prop->variant = 1;
        prop->position.components.x.parts.units = self->position.components.x.parts.units;
        prop->position.components.y.parts.units = self->position.components.y.parts.units - 16;
        prop->position.components.z.parts.units = self->position.components.z.parts.units;
        prop->rotation.heading = self->rotation.heading;
    }
}

/* 0x800ECA7C */
void YosyonkeCityProps_SpawnPuff(Model *self)
{
    short selfZ;
    unsigned randomBits;
    Unit *puff;
    puff = CreateCommonUnit();
    if (puff != 0) {
        puff->flags = 1;
        puff->type = 0;
        puff->spawnFlags |= 5;
        puff->variant = 3;
        randomBits = NEXT_RANDOM2();
        puff->position.x = (self->position.components.x.parts.units - (randomBits & 0x3f)) + 32;
        randomBits = NEXT_RANDOM2();
        puff->position.y = (self->position.components.y.parts.units - ((randomBits & 0x3f00) >> 8)) - 64;
        randomBits = NEXT_RANDOM2();
        selfZ = self->position.components.z.parts.units;
        randomBits >>= 16;
        puff->position.z = (selfZ - ((uint16_t)randomBits & 0x3f)) + 32;
        puff->spawn.values.spawnValue = 192;
    }
}

/* 0x800EC9B0 */
void YosyonkeCityProps_Examine(Model *self)
{
    int examined;
    ShortVector position;
    switch (self->step) {
        case 0:
            examined = IsPlayerExaminingEntity(self);
            if (examined != 0 && g_dialogueEvent.active == 0) {
                /* The position is copied, but the dialogue uses its default position. */
                position.x = self->position.components.x.parts.units;
                position.y = self->position.components.y.parts.units;
                position.z = self->position.components.z.parts.units;
                BeginDialogueAtPosition(0, 0, 0x12, 0, MESSAGE_YOSYONKE_CITY_JUNK_SHOP_SIGN);
                self->step = 1;
            }
            break;
        case 1:
            if (g_dialogueEvent.active == 0) {
                self->step = 0;
                QueueCollisionProbe(self, 1, -1, 0);
                return;
            }
            break;
    }
    QueueCollisionProbe(self, 1, -1, 0);
}

/* 0x800EBC28 */
void YosyonkeCityProps_ReactToHit(Model *self)
{
    ShortVector center;
    PropData *data = PROP_DATA(self);
    switch (self->step) {
        case 0:
            QueueCollisionProbe(self, 1, -1, 0);
            if ((data->hit.flags & HIT_KNOCKDOWN) != 0) {
                PlaySoundAt(SOUND_YOSYONKE_PROP_HIT, &self->position.coordinates);
                AdjustReputation(-8);
                data->riderHeightData.timer = 16;
                self->step++;
            }
            data->hit.flags = 0;
            data->hit.x = self->previousPosition.x.parts.units;
            data->hit.z = self->previousPosition.z.parts.units;
            center.x = self->position.components.x.parts.units;
            center.y = self->position.components.y.parts.units - 32;
            center.z = self->position.components.z.parts.units;
            AddHitSphere(&center.x, &data->hit, (uint32_t)self->index << 24 | (HIT_NO_LOCK_ON | 0x400010),
                         (HIT_NO_DANGER_WARNING | HIT_TOUCH));
            break;
        case 1:
            YosyonkeCityProps_SpawnPuff(self);
            if (data->riderHeightData.timer == 8) {
                self->flags &= ~ENTITY_VISIBLE;
            }
            data->riderHeightData.timer--;
            if (data->riderHeightData.timer == 0) {
                YosyonkeCityProps_SpawnPropBelow(self);
                self->state++;
                return;
            }
            break;
    }
}

/* 0x800EBA74 */
void YosyonkeCityProps_Init(Model *self)
{
    uint8_t *kind = &self->variant;
    PropData *data;
    int k;
    if (AttachEntityModelVariant(self, kind) == 0) {
        RemoveModel(self);
        return;
    }
    data = PROP_DATA(self);
    ZeroWordRange(&self->velocity, &self->entityCollision);
    ZeroWordRange(data, &data->unitData.unit.unit);
    k = self->variant;
    self->rotation.roll = 0;
    self->rotation.pitch = 0;
    switch (k) {
        case 0:
            break;
        case 1:
            self->collisionShape = &g_yosyonkeCityLiftablePropCollisionShape;
            self->extraCollisionShapes = g_yosyonkeCityLiftablePropExtraCollisionShapes;
            self->extraCollisionShapeCount = 2;
            break;
        case 2:
        case 3:
        case 4:
            self->flags |= ENTITY_DRAWN_OFF_SCREEN;
            self->spawnFlags |= SPAWN_LATE_UPDATE;
            break;
        case 5:
            self->collisionShape = &g_yosyonkeCityExaminablePropCollisionShape;
            self->extraCollisionShapes = g_yosyonkeCityExaminablePropExtraCollisionShapes;
            self->extraCollisionShapeCount = 1;
            self->airborne = 0;
            self->onEntity = 0;
            self->groundEntity = 0;
            self->touchedEntity = 0;
    }
    self->state++;
    self->step = 0;
}

/* 0x800EBA38 */
void UpdateYosyonkeCityProps(Model *self)
{
    ENTITY_HANDLER(self, g_yosyonkeCityPropsStates, state)(self);
}

#undef vertexBuffer
#undef screenPointBuffer
