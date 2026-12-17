#include "angles.h"
#include "effect_functions.h"
#include "effects_small.h"
#include "entity.h"
#include "event_scene.h"
#include "fixed_point.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "geetz_wingtip_trail_work.h"
#include "player_record.h"
#include "random.h"
#include "scalar_types.h"
#include "state_tables.h"
#include "entity_variant_dispatch.h"
#include "effect_sprite.h"
#include "player.h"
#include "stage_sparks.h"
#include "struct_copies.h"
#include "entity_allocators.h"
#include "models_misc.h"
#include "map_piece.h"

/* 0x800F293C */
void SpawnExplosionClusterSet0(SmallEntity *source)
{
    Model *model;
    model = CreateCommonModel();
    if (model != 0) {
        model->spawnFlags |= 2;
        model->flags = 1;
        model->type = 8;
        model->variant = 0;
        model->position.components.x.parts.units = source->position.x;
        model->position.components.y.parts.units = source->position.y;
        model->position.components.z.parts.units = source->position.z;
        model->spawn.values.spawnValue = 256;
        model->spawn.values.spawnValue2 = 8;
    }
}

/* 0x800F2BC4 */
void SpawnExplosionClusterPair(SmallEntity *spawner)
{
    Model *model;
    int i;
    for (i = 0; i < 2; i++) {
        model = CreateCommonModel();
        if (model != 0) {
            model->flags = 1;
            model->type = 8;
            model->variant = 0;
            model->spawnFlags |= 2;
            model->position.components.y.parts.units = spawner->position.y;
            if ((SMALL_EFFECT_DATA(spawner)->extra.watch.side & 1) != 0) {
                model->position.components.x.parts.units = spawner->position.x;
                model->position.components.z.parts.units = (i == 0 ? 192 : -192) + spawner->position.z;
            } else {
                model->position.components.x.parts.units = (i == 0 ? 192 : -192) + spawner->position.z;
                model->position.components.z.parts.units = spawner->position.x;
            }
            model->spawn.values.spawnValue = 192;
            model->spawn.values.spawnValue2 = 8;
        }
    }
}

/* 0x800F1E78 */
void UpdateCrumbleDust(SmallEntity *self)
{
    ENTITY_HANDLER(self, g_crumbleDustVariants, variant)(self);
}

/* 0x800F29B8 */
void SpawnExplosionClusterSet1(SmallEntity *source)
{
    Model *model;
    uint32_t i;
    i = 0;
    do {
        model = CreateCommonModel();
        if (model != 0) {
            model->flags = 1;
            model->type = 8;
            model->spawnFlags |= 2;
            model->variant = 0;
            model->position.components.x.parts.units = ((i & 1) ? -256 : 256) + source->position.x;
            model->position.components.y.parts.units = source->position.y;
            model->position.components.z.parts.units = source->position.z;
            model->spawn.values.spawnValue = 256;
            model->spawn.values.spawnValue2 = 8;
        }
        i++;
    } while ((int)i < 2);
}

/* 0x800F2A60 */
void SpawnExplosionClusterSet2(SmallEntity *source)
{
    Model *model;
    int i;
    for (i = 0; i < 2; i++) {
        model = CreateCommonModel();
        if (model != 0) {
            model->flags = 1;
            model->type = 8;
            model->variant = 0;
            model->spawnFlags |= 2;
            model->position.components.x.parts.units = source->position.x;
            model->position.components.y.parts.units = source->position.y;
            model->position.components.z.parts.units = source->position.z + ((i & 1) ? -256 : 256);
            model->spawn.values.spawnValue = 256;
            model->spawn.values.spawnValue2 = 8;
        }
    }
}

/* 0x800F2B0C */
void SpawnExplosionClusterSet3(SmallEntity *source)
{
    Model *model;
    int i;
    i = 0;
    do {
        model = CreateCommonModel();
        if (model != 0) {
            model->flags = 1;
            model->type = 8;
            model->spawnFlags |= 2;
            model->variant = 0;
            model->position.components.x.parts.units = source->position.x + ((i & 1) ? -256 : 256);
            model->position.components.y.parts.units = source->position.y;
            model->position.components.z.parts.units = source->position.z + (i < 2 ? -256 : 256);
            model->spawn.values.spawnValue = 256;
            model->spawn.values.spawnValue2 = 8;
        }
        i++;
    } while (i < 4);
}

/* 0x800F460C */
void CrumbleDust_Variant0(SmallEntity *self)
{
    Model *model;
    MapPieceDef *definition;
    uint32_t color;
    uint32_t sizeAngle;
    int fadeLevel;
    int height;
    int xStart;
    int xEnd;
    int zStart;
    int zEnd;
    int offset;
    int drop;
    EffectSprite *packet;
    PaddedShortVector point;

    definition = CRUMBLE_DUST_DATA(self)->definition;
    if (self->state == 0) {
        model = CreateCommonModel();
        if (model != 0) {
            model->type = 0xc;
            model->flags |= ENTITY_ACTIVE;
            model->variant = definition->breakEffect & 0xf;
            model->spawnFlags |= SPAWN_LATE_UPDATE;
            model->position.components.x.parts.units = self->position.x;
            model->position.components.y.parts.units = self->position.y;
            model->position.components.z.parts.units = self->position.z;
            model->spawn.pieceDefinition = definition;
        }
        g_crumbleDustExplosionClusterSpawners[(definition->attributes.parts.flags >> 4) & 3](self);
    }
    if (self->state < 16) {
        if (self->step == 0) {
            g_corner0U = (self->state & 3) * 0x30;
            g_corner0V = (self->state >> 2 & 1) * 0x30;
            if (self->state > 2) {
                self->step++;
            }
        } else if (self->state & 1) {
            g_corner0U = 0x90;
            g_corner0V = 0;
        } else {
            g_corner0U = 0;
            g_corner0V = 0x30;
        }
        g_corner1Uv = g_corner2Uv = g_corner3Uv = g_corner0Uv;
        g_corner1U += 0x2f;
        g_corner3U += 0x2f;
        g_corner2V += 0x2f;
        g_corner3V += 0x2f;
        fadeLevel = (16 - self->state) >> 1;
        color = fadeLevel * 10;
        color |= color << 8 | color << 16;
        sizeAngle = (self->state * 64 & 0xfff) << 16 | (self->state >> 1) + 224;
        height = self->spawn.values.spawnValue << 1;
        xStart = (definition->attributes.parts.flags & 0x10) ? -360 : -180;
        zStart = (definition->attributes.parts.flags & 0x20) ? -360 : -180;
        xEnd = -xStart;
        zEnd = -zStart;
        packet = (EffectSprite *)g_nextEffectPacket;
        for (drop = 0; drop <= height; drop += 256) {
            point.y = self->position.y - self->state * 12 - drop;
            for (offset = xStart; offset <= xEnd; offset += 256) {
                point.x = self->position.x + offset;
                point.z = self->position.z + zStart;
                if (color != 0) {
                    packet->colorCode = color | 0x2e000000;
                    packet->xy = *(uint32_t *)&point;
                    packet->z = point.z;
                    packet->uv0Clut = g_corner0Uv | 0x7c910000;
                    packet->uv1Tpage = g_corner1Uv | 0x2e0000;
                    packet->uv2 = g_corner2Uv;
                    packet->uv3 = g_corner3Uv;
                    packet->sizeAngle = sizeAngle;
                    packet->x3y3 = 0;
                    packet++;
                }
                point.x = self->position.x + offset;
                point.z = self->position.z + zEnd;
                if (color != 0) {
                    packet->colorCode = color | 0x2e000000;
                    packet->xy = *(uint32_t *)&point;
                    packet->z = point.z;
                    packet->uv0Clut = g_corner0Uv | 0x7c910000;
                    packet->uv1Tpage = g_corner1Uv | 0x2e0000;
                    packet->uv2 = g_corner2Uv;
                    packet->uv3 = g_corner3Uv;
                    packet->sizeAngle = sizeAngle;
                    packet->x3y3 = 0;
                    packet++;
                }
            }
            for (offset = zStart; offset <= zEnd; offset += 256) {
                point.x = self->position.x + xStart;
                point.z = self->position.z + offset;
                if (color != 0) {
                    packet->colorCode = color | 0x2e000000;
                    packet->xy = *(uint32_t *)&point;
                    packet->z = point.z;
                    packet->uv0Clut = g_corner0Uv | 0x7c910000;
                    packet->uv1Tpage = g_corner1Uv | 0x2e0000;
                    packet->uv2 = g_corner2Uv;
                    packet->uv3 = g_corner3Uv;
                    packet->sizeAngle = sizeAngle;
                    packet->x3y3 = 0;
                    packet++;
                }
                point.x = self->position.x + xEnd;
                point.z = self->position.z + offset;
                if (color != 0) {
                    packet->colorCode = color | 0x2e000000;
                    packet->xy = *(uint32_t *)&point;
                    packet->z = point.z;
                    packet->uv0Clut = g_corner0Uv | 0x7c910000;
                    packet->uv1Tpage = g_corner1Uv | 0x2e0000;
                    packet->uv2 = g_corner2Uv;
                    packet->uv3 = g_corner3Uv;
                    packet->sizeAngle = sizeAngle;
                    packet->x3y3 = 0;
                    packet++;
                }
            }
        }
        g_nextEffectPacket = (uint32_t *)packet;
        self->state++;
    } else {
        RemoveSmallEntity(self);
    }
}

/* 0x800FC17C */
void SpawnBrokenMapPieceAndDrawGrid(SmallEntity *self)
{
    Model *model;
    MapPieceDef *definition;
    uint32_t color;
    uint32_t sizeAngle;
    int fadeLevel;
    int height;
    int xStart;
    int xEnd;
    int zStart;
    int zEnd;
    int offset;
    int drop;
    EffectSprite *packet;
    PaddedShortVector point;

    if (self->state == 0) {
        definition = CRUMBLE_DUST_DATA(self)->definition;
        model = CreateCommonModel();
        if (model != 0) {
            model->type = 0xc;
            model->flags |= ENTITY_ACTIVE;
            model->variant = definition->breakEffect & 0xf;
            model->spawnFlags |= SPAWN_LATE_UPDATE;
            model->position.components.x.parts.units = self->position.x;
            model->position.components.y.parts.units = self->position.y;
            model->position.components.z.parts.units = self->position.z;
            model->spawn.pieceDefinition = definition;
        }
        if (definition->attributes.parts.pointOffset[0] == 0) {
            SMALL_EFFECT_DATA(self)->extra.watch.side = self->position.z < 0 ? 0 : 2;
        } else {
            SMALL_EFFECT_DATA(self)->extra.watch.side = self->position.x < 0 ? 1 : 3;
        }
        SpawnExplosionClusterPair(self);
    }
    if (self->state < 16) {
        if (self->step == 0) {
            g_corner0U = (self->state & 3) * 0x30;
            g_corner0V = (self->state >> 2 & 1) * 0x30;
            if (self->state > 2) {
                self->step++;
            }
        } else if (self->state & 1) {
            g_corner0U = 0x90;
            g_corner0V = 0;
        } else {
            g_corner0U = 0;
            g_corner0V = 0x30;
        }
        g_corner1Uv = g_corner2Uv = g_corner3Uv = g_corner0Uv;
        g_corner1U += 0x2f;
        g_corner3U += 0x2f;
        g_corner2V += 0x2f;
        g_corner3V += 0x2f;
        fadeLevel = (16 - self->state) >> 1;
        color = fadeLevel * 10;
        color |= color << 8 | color << 16;
        sizeAngle = (self->state * 64 & 0xfff) << 16 | (self->state >> 1) + 256;
        height = self->spawn.values.spawnValue << 1;
        if (SMALL_EFFECT_DATA(self)->extra.watch.side & 1) {
            xStart = -96;
            xEnd = 96;
            zStart = -400;
            zEnd = 400;
        } else {
            xStart = -400;
            xEnd = 400;
            zStart = -96;
            zEnd = 96;
        }
        packet = (EffectSprite *)g_nextEffectPacket;
        for (drop = 0; drop <= height; drop += 192) {
            point.y = self->position.y + self->spawn.values.spawnValue - self->state * 16 - drop;
            for (offset = xStart; offset <= xEnd; offset += 192) {
                point.x = self->position.x + offset;
                point.z = zStart + self->position.z;
                if (color != 0) {
                    packet->colorCode = color | 0x2e000000;
                    packet->xy = *(uint32_t *)&point;
                    packet->z = point.z;
                    packet->uv0Clut = g_corner0Uv | 0x7c910000;
                    packet->uv1Tpage = g_corner1Uv | 0x2e0000;
                    packet->uv2 = g_corner2Uv;
                    packet->uv3 = g_corner3Uv;
                    packet->sizeAngle = sizeAngle;
                    packet->x3y3 = 0;
                    packet++;
                }
                point.x = self->position.x + offset;
                point.z = zEnd + self->position.z;
                if (color != 0) {
                    packet->colorCode = color | 0x2e000000;
                    packet->xy = *(uint32_t *)&point;
                    packet->z = point.z;
                    packet->uv0Clut = g_corner0Uv | 0x7c910000;
                    packet->uv1Tpage = g_corner1Uv | 0x2e0000;
                    packet->uv2 = g_corner2Uv;
                    packet->uv3 = g_corner3Uv;
                    packet->sizeAngle = sizeAngle;
                    packet->x3y3 = 0;
                    packet++;
                }
            }
            for (offset = zStart; offset <= zEnd; offset += 192) {
                point.x = self->position.x + xStart;
                point.z = offset + self->position.z;
                if (color != 0) {
                    packet->colorCode = color | 0x2e000000;
                    packet->xy = *(uint32_t *)&point;
                    packet->z = point.z;
                    packet->uv0Clut = g_corner0Uv | 0x7c910000;
                    packet->uv1Tpage = g_corner1Uv | 0x2e0000;
                    packet->uv2 = g_corner2Uv;
                    packet->uv3 = g_corner3Uv;
                    packet->sizeAngle = sizeAngle;
                    packet->x3y3 = 0;
                    packet++;
                }
                point.x = self->position.x + xEnd;
                point.z = offset + self->position.z;
                if (color != 0) {
                    packet->colorCode = color | 0x2e000000;
                    packet->xy = *(uint32_t *)&point;
                    packet->z = point.z;
                    packet->uv0Clut = g_corner0Uv | 0x7c910000;
                    packet->uv1Tpage = g_corner1Uv | 0x2e0000;
                    packet->uv2 = g_corner2Uv;
                    packet->uv3 = g_corner3Uv;
                    packet->sizeAngle = sizeAngle;
                    packet->x3y3 = 0;
                    packet++;
                }
            }
        }
        g_nextEffectPacket = (uint32_t *)packet;
        self->state++;
    } else {
        RemoveSmallEntity(self);
    }
}

/* 0x800F8244 */
void UpdateDebrisBurst_Icefield(SmallEntity *self)
{
    Model *pieceModel;
    Unit *pieceUnit;
    short size;
    short i;
    uint32_t variantSeed;
    uint32_t secondSeed;
    uint32_t puffSeed;
    int xOffset;
    int zOffset;
    for (i = 0; i < 4; i++) {
        pieceModel = CreateStageModel();
        if (pieceModel != 0) {
            pieceModel->flags = 1;
            pieceModel->type = 0x20;
            pieceModel->spawnFlags |= 2;
            variantSeed = NEXT_RANDOM_SEED2(g_randomSeed);
            g_randomSeed = variantSeed;
            pieceModel->variant = ((uint8_t)variantSeed & 1) + 2;
            xOffset = (g_randomSeed >> 1 & 0xff) - 128;
            pieceModel->position.components.x.value = (self->position.x - xOffset) << 16;
            zOffset = (g_randomSeed >> 9 & 0x7f) + 64;
            pieceModel->position.components.z.value = (self->position.z - zOffset) << 16;
            pieceModel->velocity.y = (uint16_t)-1536 - (g_randomSeed >> 16 & 0x3ff);
            pieceModel->velocity.z = (uint16_t)-608 - (g_randomSeed >> 22 & 0x1ff);
            secondSeed = NEXT_RANDOM_SEED2(g_randomSeed);
            g_randomSeed = secondSeed;
            size = pieceModel->scale.x = pieceModel->scale.y = pieceModel->scale.z = (secondSeed & 0x7ff) + 5120;
            pieceModel->position.components.y.value =
                (self->position.y + -64 * (1 << i) + (secondSeed >> 11 & 0xf) - (short)(size >> 6)) << 16;
            pieceModel->acceleration.y = 192;
            pieceModel->rotation.heading = secondSeed >> 15 & ANGLE_MASK;
            pieceModel->spawn.settings.spawnSetting = 0;
        }
    }
    for (i = 0; i < 8; i++) {
        pieceUnit = CreateCommonUnit();
        if (pieceUnit != 0) {
            pieceUnit->flags = 1;
            pieceUnit->type = 0;
            pieceUnit->spawnFlags |= 5;
            pieceUnit->variant = 3;
            puffSeed = NEXT_RANDOM_SEED2(g_randomSeed);
            g_randomSeed = puffSeed;
            pieceUnit->position.x = self->position.x + 128 - (puffSeed & 0xff);
            pieceUnit->position.y = self->position.y - (puffSeed >> 8 & 0x7f);
            pieceUnit->position.z = self->position.z + 128 - (puffSeed >> 15 & 0xff);
            pieceUnit->spawn.values.spawnValue = (puffSeed >> 23 & 0x1f) + 256;
        }
    }
    RemoveSmallEntity(self);
}

/* 0x800FDE90 */
void UpdateCrumbleDust_MandaRuinsB(SmallEntity *self)
{
    Model *model;
    MapPiece *piece;
    MapPieceDef *definition;
    uint32_t color;
    uint32_t sizeAngle;
    int fadeLevel;
    int height;
    int xStart;
    int xEnd;
    int zStart;
    int zEnd;
    int offset;
    int drop;
    EffectSprite *packet;
    PaddedShortVector point;

    if (self->state == 0) {
        piece = CRUMBLE_DUST_DATA(self)->piece;
        definition = CRUMBLE_DUST_DATA(self)->definition;
        model = CreateCommonModel();
        if (model != 0) {
            model->type = 0xc;
            model->flags |= ENTITY_ACTIVE;
            model->variant = definition->breakEffect & 0xf;
            model->spawnFlags |= SPAWN_LATE_UPDATE;
            model->position.components.x.parts.units = self->position.x;
            model->position.components.y.parts.units = self->position.y;
            model->position.components.z.parts.units = self->position.z;
            model->spawn.pieceDefinition = definition;
            model = CreateCommonModel();
            if (model != 0) {
                model->flags = 1;
                model->type = 8;
                model->variant = 0;
                model->spawnFlags |= 2;
                model->position.components.x.parts.units = self->position.x;
                model->position.components.y.parts.units = self->position.y;
                model->position.components.z.parts.units = self->position.z;
                model->spawn.values.spawnValue =
                    (((uint16_t)self->spawn.values.spawnValue2 + (uint16_t)self->spawn.values.spawnValue * 2) >> 1) +
                    32;
                model->spawn.values.spawnValue2 = ((piece->state & 3) + 1) * 4;
            }
        }
        if (self->variant == 0) {
            SetMapPieceState(g_mapCells[63 - g_mapCellMinX + g_mapCellCountX * (62 - g_mapCellMinZ)].attribute, 2);
        } else {
            SetMapPieceState(g_mapCells[61 - g_mapCellMinX + g_mapCellCountX * (63 - g_mapCellMinZ)].attribute, 2);
        }
    }
    if (self->state < 16) {
        if (self->step == 0) {
            g_corner0U = (self->state & 3) * 0x30;
            g_corner0V = (self->state >> 2 & 1) * 0x30;
            if (self->state > 2) {
                self->step++;
            }
        } else if (self->state & 1) {
            g_corner0U = 0x90;
            g_corner0V = 0;
        } else {
            g_corner0U = 0;
            g_corner0V = 0x30;
        }
        g_corner1Uv = g_corner2Uv = g_corner3Uv = g_corner0Uv;
        g_corner1U += 0x2f;
        g_corner3U += 0x2f;
        g_corner2V += 0x2f;
        g_corner3V += 0x2f;
        fadeLevel = (16 - self->state) >> 1;
        color = fadeLevel * 10;
        color |= color << 8 | color << 16;
        sizeAngle = (self->state * 64 & 0xfff) << 16 | (self->state >> 1) + 256;
        height = self->spawn.values.spawnValue << 1;
        if (self->variant == 0) {
            xStart = -400;
            xEnd = 400;
            zStart = -128;
            zEnd = 256;
        } else {
            xStart = -128;
            xEnd = 256;
            zStart = -400;
            zEnd = 400;
        }
        packet = (EffectSprite *)g_nextEffectPacket;
        for (drop = 0; drop <= height; drop += 192) {
            point.y = self->position.y - self->state * 16 - drop;
            for (offset = xStart; offset <= xEnd; offset += 192) {
                point.x = self->position.x + offset;
                point.z = self->position.z + zStart;
                if (color != 0) {
                    packet->colorCode = color | 0x2e000000;
                    packet->xy = *(uint32_t *)&point;
                    packet->z = point.z;
                    packet->uv0Clut = g_corner0Uv | 0x7c910000;
                    packet->uv1Tpage = g_corner1Uv | 0x2e0000;
                    packet->uv2 = g_corner2Uv;
                    packet->uv3 = g_corner3Uv;
                    packet->sizeAngle = sizeAngle;
                    packet->x3y3 = 0;
                    packet++;
                }
                point.x = self->position.x + offset;
                point.z = self->position.z + zEnd;
                if (color != 0) {
                    packet->colorCode = color | 0x2e000000;
                    packet->xy = *(uint32_t *)&point;
                    packet->z = point.z;
                    packet->uv0Clut = g_corner0Uv | 0x7c910000;
                    packet->uv1Tpage = g_corner1Uv | 0x2e0000;
                    packet->uv2 = g_corner2Uv;
                    packet->uv3 = g_corner3Uv;
                    packet->sizeAngle = sizeAngle;
                    packet->x3y3 = 0;
                    packet++;
                }
            }
            for (offset = zStart; offset <= zEnd; offset += 192) {
                point.x = self->position.x + xStart;
                point.z = self->position.z + offset;
                if (color != 0) {
                    packet->colorCode = color | 0x2e000000;
                    packet->xy = *(uint32_t *)&point;
                    packet->z = point.z;
                    packet->uv0Clut = g_corner0Uv | 0x7c910000;
                    packet->uv1Tpage = g_corner1Uv | 0x2e0000;
                    packet->uv2 = g_corner2Uv;
                    packet->uv3 = g_corner3Uv;
                    packet->sizeAngle = sizeAngle;
                    packet->x3y3 = 0;
                    packet++;
                }
                point.x = self->position.x + xEnd;
                point.z = self->position.z + offset;
                if (color != 0) {
                    packet->colorCode = color | 0x2e000000;
                    packet->xy = *(uint32_t *)&point;
                    packet->z = point.z;
                    packet->uv0Clut = g_corner0Uv | 0x7c910000;
                    packet->uv1Tpage = g_corner1Uv | 0x2e0000;
                    packet->uv2 = g_corner2Uv;
                    packet->uv3 = g_corner3Uv;
                    packet->sizeAngle = sizeAngle;
                    packet->x3y3 = 0;
                    packet++;
                }
            }
        }
        g_nextEffectPacket = (uint32_t *)packet;
        self->state++;
    } else {
        RemoveSmallEntity(self);
    }
}

extern SmallEntityFunc g_kimotomaCavernsCrumbleDustVariants[];

/* 0x800FB0C4 */
void KimotomaCaverns_UpdateCrumbleDust(SmallEntity *self)
{
    ENTITY_HANDLER(self, g_kimotomaCavernsCrumbleDustVariants, variant)(self);
}
