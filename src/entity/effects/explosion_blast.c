#include "pose.h"
#include "model_matrix_work.h"
#include "ps1_libgte.h"
#include <INLINE_C.H>
#include "blast_ring_work.h"
#include "entity.h"
#include "explosion_blast.h"
#include "flag_names.h"
#include "game_functions.h"
#include "game_macros.h"
#include "libgpu.h"
#include "map_trigger_search.h"
#include "camera_orbit.h"
#include "game_globals.h"
#include "gpu_primitives.h"
#include "packet_tags.h"
#include "random.h"
#include "struct_copies.h"
#include "entity_views.h"
#include "entity_allocators.h"

/* 0x801010CC */
ExplosionBlastSettings g_explosionBlastSettings[18] = {
    { 96, 320, 80, 32, 2, { 128, 128, 128 } },   { 96, 256, 80, 32, 2, { 96, 96, 128 } },
    { 96, 192, 80, 32, 2, { 32, 32, 128 } },     { 96, 384, 64, 32, 3, { 128, 128, 128 } },
    { 96, 320, 64, 32, 3, { 128, 128, 96 } },    { 96, 256, 64, 32, 3, { 128, 128, 32 } },
    { 32, 512, 128, 8, 4, { 192, 64, 0 } },      { 128, 512, 112, 32, 2, { 128, 128, 128 } },
    { 256, 512, 64, 8, 3, { 192, 64, 0 } },      { 96, 320, 56, 16, 2, { 32, 64, 128 } },
    { 64, 512, 64, 16, 2, { 48, 96, 0 } },       { 32, 512, 256, 128, 4, { 192, 64, 0 } },
    { 128, 448, 224, 112, 2, { 160, 128, 96 } }, { 256, 384, 128, 96, 3, { 224, 32, 0 } },
    { 64, 256, 64, 16, 2, { 192, 64, 64 } },     { 96, 512, 128, 64, 4, { 160, 32, 192 } },
    { 128, 448, 112, 64, 2, { 128, 96, 160 } },  { 160, 384, 96, 64, 3, { 192, 0, 224 } },
};

/* 0x800F1CA4 */
void ExplosionBlast_Init(SceneObject *self)
{
    ExplosionBlastData *data;
    Unit *unit;
    ExplosionBlastSettings *settings;

    ENTITY_START_STATE(self, 1);
    data = (ExplosionBlastData *)&self->data;
    ZeroWordRange(data, &self->data.words[7]);
    if ((self->variant & 0x80) == 0) {
        settings = &g_explosionBlastSettings[self->variant];
        data->baseSize = settings->baseSize;
        data->swing = settings->swing;
        self->velocity.x = settings->sizeStep;
        self->velocity.y = settings->phaseStep;
        data->hitRadius = settings->hitRadius;
        data->color = (settings->color[2] << 16) | (settings->color[1] << 8) | settings->color[0];
        data->phase = 8;
        data->hit.x = self->position.components.x.parts.units;
        data->hit.z = self->position.components.z.parts.units;
        unit = CreateStageUnit();
        if (unit == 0) {
            RemoveObject(self);
            return;
        }
        unit->flags = 1;
        unit->type = 3;
        unit->spawnFlags |= 6;
        unit->spawn.settings.spawnSetting = 0;
        unit->spawn.settings.spawnSetting2 = self->spawn.settings.spawnSetting2;
        unit->spawn.values.spawnValue2 =
            ((signed char)data->phase / self->velocity.y + 1) * self->velocity.x + data->baseSize;
        ((BlastRingWork *)&unit->data)->owner = self;
        data->unit = unit;
    } else {
        data->script = g_explosionBlastScripts[self->variant & 0x7f];
        data->timer = 0;
    }
    ExplosionBlast_Update(self);
}

/* 0x800F1E64 */
void ExplosionBlast_Update(SceneObject *self)
{
    if (!(self->variant & 0x80))
        ExplosionBlast_Swing(self);
    else
        ExplosionBlast_SpawnFromScript(self);
}

/* 0x800F3330 */
void ExplosionBlast_Swing(SceneObject *self)
{
    Unit *unit;
    ExplosionBlastData *data;
    BlastRingWork *ring;
    EntityBody *player;
    int radius;
    int swingScale;
    char swing;
    short *posX = &self->position.components.x.parts.units;
    data = (ExplosionBlastData *)&self->data;
    unit = data->unit;
    unit->position.x = *posX;
    unit->position.y = self->position.components.y.parts.units;
    unit->position.z = self->position.components.z.parts.units;
    ring = (BlastRingWork *)&unit->data;
    ring->radius = data->baseSize;
    ring->height = data->swing;
    ring->color = data->color;
    ring->phase = data->phase;
    switch (*(signed char *)&self->spawn.settings.spawnSetting) {
        case 1:
            player = &g_playerEntity;
            if (player->airborne == 0) {
                swingScale = data->swing * g_sinTable64[(signed char)data->phase];
                radius = swingScale >> 13;
                g_workPointWord = 0;
                g_workPoint.parts.z = data->baseSize;
                ((uint32_t *)&g_modelViewMatrix)[0] = 4096;
                ((uint32_t *)&g_modelViewMatrix)[1] = 0;
                ((uint32_t *)&g_modelViewMatrix)[2] = 4096;
                ((uint32_t *)&g_modelViewMatrix)[3] = 0;
                ((uint32_t *)&g_modelViewMatrix)[4] = 4096;
                ((uint32_t *)&g_modelViewMatrix)[5] = 0;
                ((uint32_t *)&g_modelViewMatrix)[6] = 0;
                ((uint32_t *)&g_modelViewMatrix)[7] = 0;
                RotMatrixY(GetHeadingTo(&self->position.coordinates, &player->position.coordinates),
                           &g_modelViewMatrix);
                gte_SetRotMatrix(&g_modelViewMatrix);
                gte_SetTransMatrix(&g_modelViewMatrix);
                gte_ldv0(&g_workPoint);
                gte_rt();
                gte_stlvnl(&g_secondaryModelWork.projectedPoint);
                g_workPoint.parts.x = *posX + (short)g_secondaryModelWork.projectedPoint.x;
                g_workPoint.parts.y = self->position.components.y.parts.units - radius;
                g_workPoint.parts.z =
                    self->position.components.z.parts.units + (short)g_secondaryModelWork.projectedPoint.z;
                AddHitSphere(&g_workPoint.point.x, &data->hit,
                             (0x680000 | ((uint32_t)self->index << 24)) | (swingScale >> 15),
                             data->hitRadius | 0x180000);
            }
            break;
        case 2:
            g_workPoint.parts.x = *posX;
            g_workPoint.parts.y = self->position.components.y.parts.units;
            g_workPoint.parts.z = self->position.components.z.parts.units;
            radius = data->baseSize;
            if (radius > 2048) {
                radius = 2048;
            }
            AddHitSphere(&g_workPoint.point.x, &data->hit, (0xa80000 | ((uint32_t)self->index << 24)) | (radius >> 2),
                         data->hitRadius | (HIT_NO_DANGER_WARNING | HIT_ATTACK | HIT_KNOCKDOWN));
            break;
    }
    swing = data->phase;
    data->baseSize += self->velocity.x;
    data->phase = swing + *(signed char *)&self->velocity.y;
    if ((data->phase & 0x20) != 0) {
        unit->spawn.settings.spawnSetting = 1;
        RemoveObject(self);
    }
}

/* 0x800F21A4 */
void ExplosionBlast_SpawnFromScript(SceneObject *self)
{
    short delay;
    SceneObject *blast;
    BlastScriptStep *script;
    ExplosionBlastData *data = EXPLOSION_BLAST_DATA(self);
    if (data->timer != 0) {
        data->timer--;
        return;
    }
    script = data->script;
    while (1) {
        if (script->variant < 0) {
            RemoveObject(self);
            return;
        }
        blast = CreateStageObject();
        if (blast != 0) {
            blast->flags = 1;
            blast->type = 3;
            blast->variant = script->variant;
            blast->spawnFlags |= 2;
            blast->spawn.settings.spawnSetting = script->setting;
            blast->spawn.settings.spawnSetting2 = self->spawn.settings.spawnSetting2;
            blast->position = self->position;
        }
        delay = script->delay;
        script++;
        data->timer = delay;
        if (delay == 0)
            continue;
        break;
    }
    data->script = script;
}

/* The ring's center in view space and the corners of one segment, kept in fast memory. */
#define ringCenterView (*(LongVector *)FAST_MEMORY(0x1F800160))
#define previousTop (*(PaddedShortVector *)FAST_MEMORY(0x1F800120))
#define previousBottom (*(PaddedShortVector *)FAST_MEMORY(0x1F800128))
#define nextTop (*(PaddedShortVector *)FAST_MEMORY(0x1F800130))
#define nextBottom (*(PaddedShortVector *)FAST_MEMORY(0x1F800138))

/* 0x800F46F8 */
void UpdateBlastRing(Unit *self)
{
    SceneObject *owner;
    int height;
    int x;
    int y;
    int z;
    int radius;
    uint32_t color;
    int depth;
    unsigned int segment;
    uint32_t *packet;
    uint32_t *modePacket;
    BlastRingWork *ring = (BlastRingWork *)&self->data;

    owner = ring->owner;
    gte_SetRotMatrix(&g_viewMatrix);
    gte_SetTransMatrix(&g_viewMatrix);
    x = self->position.x;
    y = self->position.y;
    z = self->position.z;
    radius = ring->radius;
    height = ring->height * g_sinTable64[ring->phase] >> 13;
    color = ring->color;
    previousTop.x = x;
    previousTop.y = y;
    previousTop.z = z;
    gte_ldv0(&previousTop);
    gte_rt();
    gte_stlvnl(&ringCenterView);
    if (ringCenterView.z + self->spawn.values.spawnValue2 < g_drawDistance * 4 && ringCenterView.z >= 192) {
        previousBottom.x = previousTop.x = x + (radius * g_cosTable64[0] >> 12);
        previousBottom.z = previousTop.z = z + (radius * g_sinTable64[0] >> 12);
        previousBottom.y = nextBottom.y = y;
        packet = g_nextPacket;
        BeginFIBlastRing(self, radius, height, color, (signed char)self->spawn.settings.spawnSetting2); /* frame interpolation */
        segment = 15;
        do {
            modePacket = packet;
            packet += 2;
            packet[0] = 0x8000000;
            packet[1] = 0x3a000000;
            packet[3] = color;
            packet[5] = 0;
            packet[7] = color;
            if ((signed char)self->spawn.settings.spawnSetting2 == 0) {
                nextTop.y = previousTop.y = y - height - (height >> (NEXT_RANDOM2() & 3));
            } else {
                nextTop.y = previousTop.y = y + height - (height >> (NEXT_RANDOM2() & 3));
            }
            AddFIBlastRingSegment(g_randomSeed & 3); /* frame interpolation */
            nextBottom.x = nextTop.x = x + (radius * g_cosTable64[segment << 2] >> 12);
            nextBottom.z = nextTop.z = z + (radius * g_sinTable64[segment << 2] >> 12);
            gte_ldv0(&previousTop);
            gte_ldv1(&previousBottom);
            gte_ldv2(&nextTop);
            gte_rtpt();
            gte_stsxy3_g3(packet);
            gte_ldv0(&nextBottom);
            gte_rtps();
            gte_stsxy(packet + 8);
            gte_avsz4();
            gte_stszotz(&depth);
            addPrims(g_orderingTable + depth, packet, packet);
            setDrawTPage(modePacket, 0, 1, 0x20);
            addPrims(g_orderingTable + depth, modePacket, modePacket);
            *(uint32_t *)&previousTop = *(uint32_t *)&nextTop;
            *(uint32_t *)&previousTop.z = *(uint32_t *)&nextTop.z;
            *(uint32_t *)&previousBottom = *(uint32_t *)&nextBottom;
            *(uint32_t *)&previousBottom.z = *(uint32_t *)&nextBottom.z;
            packet += 9;
        } while (segment-- > 0);
        g_nextPacket = packet;
        EndFIBlastRing(); /* frame interpolation */
    }
    if ((signed char)self->spawn.settings.spawnSetting != 0 || (signed char)owner->flags == 0) {
        RemoveUnit(self);
    }
}

extern SceneObjectFunc g_explosionBlastStates[];
extern SceneObjectFunc g_sulphurBottomDeckExplosionBlastStates[];
extern SceneObjectFunc g_pokteVillageExplosionBlastStates[];
extern SceneObjectFunc g_pokteCavernsBExplosionBlastStates[];
extern SceneObjectFunc g_motherZoneFExplosionBlastStates[];
extern SceneObjectFunc g_motherZoneDExplosionBlastStates[];
extern SceneObjectFunc g_motherZoneAExplosionBlastStates[];
extern SceneObjectFunc g_mandaRuinsCExplosionBlastStates[];
extern SceneObjectFunc g_mandaRuinsAExplosionBlastStates[];
extern SceneObjectFunc g_kimotomaEExplosionBlastStates[];
extern SceneObjectFunc g_kimotomaCExplosionBlastStates[];
extern SceneObjectFunc g_defenseAreaBExplosionBlastStates[];
extern SceneObjectFunc g_defenseAreaAExplosionBlastStates[];
extern SceneObjectFunc g_abandonedMineExplosionBlastStates[];

/* 0x800F30B0 */
void UpdateExplosionBlast(SceneObject *self)
{
    self->previousPosition = self->position.coordinates;
    SCENE_OBJECT_DATA(self)->facing.previous = SCENE_OBJECT_DATA(self)->facing.current;
    self->wasAirborne = self->airborne;
    g_explosionBlastStates[self->state](self);
}

void UpdateExplosionBlast_PokteVillage(SceneObject *self)
{
    self->previousPosition = self->position.coordinates;
    SCENE_OBJECT_DATA(self)->facing.previous = SCENE_OBJECT_DATA(self)->facing.current;
    self->wasAirborne = self->airborne;
    g_pokteVillageExplosionBlastStates[self->state](self);
}

void UpdateExplosionBlast_AbandonedMine(SceneObject *self)
{
    self->previousPosition = self->position.coordinates;
    SCENE_OBJECT_DATA(self)->facing.previous = SCENE_OBJECT_DATA(self)->facing.current;
    self->wasAirborne = self->airborne;
    g_abandonedMineExplosionBlastStates[self->state](self);
}

void UpdateExplosionBlast_MandaRuinsA(SceneObject *self)
{
    self->previousPosition = self->position.coordinates;
    SCENE_OBJECT_DATA(self)->facing.previous = SCENE_OBJECT_DATA(self)->facing.current;
    self->wasAirborne = self->airborne;
    g_mandaRuinsAExplosionBlastStates[self->state](self);
}

void UpdateExplosionBlast_MandaRuinsC(SceneObject *self)
{
    self->previousPosition = self->position.coordinates;
    SCENE_OBJECT_DATA(self)->facing.previous = SCENE_OBJECT_DATA(self)->facing.current;
    self->wasAirborne = self->airborne;
    g_mandaRuinsCExplosionBlastStates[self->state](self);
}

void UpdateExplosionBlast_KimotomaC(SceneObject *self)
{
    self->previousPosition = self->position.coordinates;
    SCENE_OBJECT_DATA(self)->facing.previous = SCENE_OBJECT_DATA(self)->facing.current;
    self->wasAirborne = self->airborne;
    g_kimotomaCExplosionBlastStates[self->state](self);
}

void UpdateExplosionBlast_KimotomaE(SceneObject *self)
{
    self->previousPosition = self->position.coordinates;
    SCENE_OBJECT_DATA(self)->facing.previous = SCENE_OBJECT_DATA(self)->facing.current;
    self->wasAirborne = self->airborne;
    g_kimotomaEExplosionBlastStates[self->state](self);
}

void UpdateExplosionBlast_DefenseAreaA(SceneObject *self)
{
    self->previousPosition = self->position.coordinates;
    SCENE_OBJECT_DATA(self)->facing.previous = SCENE_OBJECT_DATA(self)->facing.current;
    self->wasAirborne = self->airborne;
    g_defenseAreaAExplosionBlastStates[self->state](self);
}

void UpdateExplosionBlast_DefenseAreaB(SceneObject *self)
{
    self->previousPosition = self->position.coordinates;
    SCENE_OBJECT_DATA(self)->facing.previous = SCENE_OBJECT_DATA(self)->facing.current;
    self->wasAirborne = self->airborne;
    g_defenseAreaBExplosionBlastStates[self->state](self);
}

void UpdateExplosionBlast_MotherZoneA(SceneObject *self)
{
    self->previousPosition = self->position.coordinates;
    SCENE_OBJECT_DATA(self)->facing.previous = SCENE_OBJECT_DATA(self)->facing.current;
    self->wasAirborne = self->airborne;
    g_motherZoneAExplosionBlastStates[self->state](self);
}

void UpdateExplosionBlast_SulphurBottomDeck(SceneObject *self)
{
    self->previousPosition = self->position.coordinates;
    SCENE_OBJECT_DATA(self)->facing.previous = SCENE_OBJECT_DATA(self)->facing.current;
    self->wasAirborne = self->airborne;
    g_sulphurBottomDeckExplosionBlastStates[self->state](self);
}

void UpdateExplosionBlast_MotherZoneD(SceneObject *self)
{
    self->previousPosition = self->position.coordinates;
    SCENE_OBJECT_DATA(self)->facing.previous = SCENE_OBJECT_DATA(self)->facing.current;
    self->wasAirborne = self->airborne;
    g_motherZoneDExplosionBlastStates[self->state](self);
}

void UpdateExplosionBlast_PokteCavernsB(SceneObject *self)
{
    self->previousPosition = self->position.coordinates;
    SCENE_OBJECT_DATA(self)->facing.previous = SCENE_OBJECT_DATA(self)->facing.current;
    self->wasAirborne = self->airborne;
    g_pokteCavernsBExplosionBlastStates[self->state](self);
}

void UpdateExplosionBlast_MotherZoneF(SceneObject *self)
{
    self->previousPosition = self->position.coordinates;
    SCENE_OBJECT_DATA(self)->facing.previous = SCENE_OBJECT_DATA(self)->facing.current;
    self->wasAirborne = self->airborne;
    g_motherZoneFExplosionBlastStates[self->state](self);
}
