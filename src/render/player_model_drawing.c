#include "model_drawing_work.h"
#include "pose.h"
#include "game_macros.h"
#include "player_drawing.h"
#include "player_initialization.h"
#include "animation_playback.h"
#include "sky_effects.h"
#include "mesh.h"
#include "map_tile_work.h"
#include "packet_tags.h"
#include "main_game_loop.h"
#include <INLINE_C.H>

/* The loaded body file, with its mesh data, its textures and the parts whose meshes share vertices. */
#define bodyFile ((uint8_t *)FILE_MEMORY(0x80110800))
#define bodyTextures ((uint32_t *)FILE_MEMORY(0x80110860))
#define partsWithSharedVertices (*(uint16_t *)FILE_MEMORY(0x80110872))

/* 0x80078D80 */
uint8_t g_playerMeshVariants[4][5] = { { 0, 1, 2, 4, 6 }, { 0, 1, 3, 4, 6 }, { 0, 1, 2, 5, 6 }, { 0, 1, 3, 5, 6 } };

/* 0x80078D94 */
uint8_t g_playerMeshParts[20] = { 0, 8, 9, 10, 12, 13, 1, 1, 1, 2, 3, 4, 5, 6, 7, 11, 14, 0, 0, 0 };

/* 0x80078DA8 */
uint8_t g_playerMeshGroupSizes[8] = { 6, 3, 3, 3, 2, 0, 0, 0 };

/* 0x80023434 */
void DrawPlayerModel(Player *player)
{
    uint8_t *mesh;
    int weaponVariant;
    int i;
    int j;
    int meshIndex;
    int meshCount;
    uint8_t meshVariant;
    uint8_t *modelData;
    int part;
    signed char customMesh;
    VECTOR partTranslation;
    int n;
    uint32_t *dst;
    uint32_t *src;
    int baseColor;
    int tint;
    int red;
    int green;
    int blue;

    weaponVariant = 0;
    if (player->currentSpecialWeapon > 1) {
        weaponVariant = 1;
    }
    if (player->currentMainWeapon > 1) {
        weaponVariant += 2;
    }
    meshIndex = 0;
    for (i = 0; i < 5; i++) {
        meshCount = g_playerMeshGroupSizes[i];
        modelData = bodyFile;
        meshVariant = g_playerMeshVariants[weaponVariant][i];
        mesh = g_playerMeshes[g_playerBodyFileVariant * 7 + meshVariant];
        for (j = 0; j < meshCount; mesh += 24, meshIndex++, j++) {
            part = g_playerMeshParts[meshIndex];
            if ((player->hiddenParts >> part) & 1) {
                continue;
            }
            if (part == 4) {
                if (meshVariant == 2 && (customMesh = player->handMesh) != 0) {
                    mesh = player->stageMeshes + (customMesh - 1) * 24;
                    modelData = player->stageMeshes - 4;
                }
            } else if (part == 7 && meshVariant == 4 && (customMesh = player->otherHandMesh) != 0) {
                mesh = player->stageMeshes + (customMesh - 1) * 24;
                modelData = player->stageMeshes - 4;
            }
            gte_SetRotMatrix(&g_viewMatrix);
            gte_ldclmv(&player->partMatrices[part].rotation[0][0]);
            gte_rtir();
            gte_stclmv(&g_modelViewMatrix.rotation[0][0]);
            gte_ldclmv(&player->partMatrices[part].rotation[0][1]);
            gte_rtir();
            gte_stclmv(&g_modelViewMatrix.rotation[0][1]);
            gte_ldclmv(&player->partMatrices[part].rotation[0][2]);
            gte_rtir();
            gte_stclmv(&g_modelViewMatrix.rotation[0][2]);
            if ((partsWithSharedVertices >> part) & 1) {
                g_modelDrawFlags |= MODEL_DRAW_SHARED_VERTICES;
            } else {
                g_modelDrawFlags &= ~MODEL_DRAW_SHARED_VERTICES;
            }
            gte_SetRotMatrix(&g_viewMatrix);
            gte_ldv0(&player->partPositions[part]);
            gte_rtv0();
            gte_stlvnl(&partTranslation);
            g_modelViewMatrix.translation[0] = g_viewMatrix.translation[0] + partTranslation.x;
            g_modelViewMatrix.translation[1] = g_viewMatrix.translation[1] + partTranslation.y;
            g_modelViewMatrix.translation[2] = g_viewMatrix.translation[2] + partTranslation.z;
            gte_SetRotMatrix(&g_modelViewMatrix);
            gte_SetTransMatrix(&g_modelViewMatrix);
            g_modelDrawFlags &= ~(MODEL_DRAW_BLEND_MODE | MODEL_DRAW_SEMI_TRANSPARENT);
            g_modelDrawFlags |=
                (player->partPositions[part].blend << 16) & (MODEL_DRAW_BLEND_MODE | MODEL_DRAW_SEMI_TRANSPARENT);
            if (i != 1) {
                g_modelExtraUv = 0;
            } else if (j == 1) {
                part = player->eyeFrame % 20;
                g_modelExtraUvOffset = (part % 4) << 6 | (uint16_t)(part >> 2) * 0x3300;
                g_modelExtraTpage = player->eyeFrame / 20;
            } else if (j == 2) {
                part = player->mouthFrame % 20;
                g_modelExtraUvOffset = (part % 4) << 6 | (uint16_t)(part >> 2) * 0x3300;
                g_modelExtraTpage = player->mouthFrame / 20;
            }
            if (player->tint != player->appliedTint) {
                dst = (uint32_t *)(modelData + ((int *)mesh)[4]);
                src = (uint32_t *)(modelData + ((int *)mesh)[5]);
                part = mesh[2];
                for (n = 0; n < part; n++) {
                    baseColor = src[n];
                    tint = player->tint;
                    red = (baseColor & 0xff) + (tint & 0xff) - 128;
                    green = (baseColor >> 8 & 0xff) + (tint >> 8 & 0xff) - 128;
                    baseColor = (baseColor >> 16 & 0xff) + (tint >> 16 & 0xff) - 128;
                    red = red < 0 ? 0 : red > 255 ? 255 : red;
                    green = green < 0 ? 0 : green > 255 ? 255 : green;
                    blue = baseColor < 0 ? 0 : baseColor > 255 ? 255 : baseColor;
                    dst[n] = red | green << 8 | blue << 16;
                }
            }
            ADD_FI_PLAYER_PART(player, mesh, modelData, bodyTextures, g_playerMeshParts[meshIndex]); /* frame interpolation */
            EmitPlayerModelGeometry((uint32_t *)mesh, modelData, bodyTextures);
        }
    }
    player->appliedTint = player->tint & 0xffffff;
}

/* 0x80023AE0 */
void EmitPlayerModelGeometry(uint32_t *mesh, uint8_t *modelData, uint32_t *textures)
{
    /* The original reuses each local for several values; see each use. */
    int sz[3];
    int n;
    int otz;
    uint32_t flags;
    uint32_t hdr;
    int sh;
    uint32_t nv;
    uint32_t *vp;
    SVECTOR *in;
    uint32_t *out;
    uint16_t *depth;
    uint32_t w0;
    uint32_t w1;
    uint32_t w2;
    uint32_t *ot;
    uint32_t command;
    MeshPolygon *polygon;
    MapTileQuadPacket *packet;

    in = g_meshVertexInput;
    out = g_meshScreenXY;
    depth = g_meshDepths;
    flags = g_modelWork.drawFlags.signedValue;
    hdr = mesh[0];
    nv = hdr >> 16 & 0xff;
    sh = 6 - (hdr >> 24);
    vp = (uint32_t *)modelData + ((int)mesh[3] >> 2);
    w0 = vp[0];
    w1 = vp[1];
    w2 = vp[2];
    ot = g_playerOrderingTables[g_drawBufferIndex];
    vp += 3;
    in[0].x = (short)(w0 << 6) >> sh;
    in[0].y = (short)(w0 >> 4) >> sh;
    in[0].z = (short)(w0 >> 14) >> sh;
    in[1].x = (short)(w1 << 6) >> sh;
    in[1].y = (short)(w1 >> 4) >> sh;
    in[1].z = (short)(w1 >> 14) >> sh;
    in[2].x = (short)(w2 << 6) >> sh;
    in[2].y = (short)(w2 >> 4) >> sh;
    in[2].z = (short)(w2 >> 14) >> sh;
    /* Each pass projects three corners while the next three are unpacked. */
    for (n = 0; n < nv; n += 3) {
        gte_ldv3c(g_meshVertexInput);
        w0 = vp[0];
        w1 = vp[1];
        w2 = vp[2];
        gte_rtpt_b();
        in[0].x = (short)(w0 << 6) >> sh;
        in[0].y = (short)(w0 >> 4) >> sh;
        in[0].z = (short)(w0 >> 14) >> sh;
        in[1].x = (short)(w1 << 6) >> sh;
        in[1].y = (short)(w1 >> 4) >> sh;
        in[1].z = (short)(w1 >> 14) >> sh;
        gte_stsxy3c(out);
        in[2].x = (short)(w2 << 6) >> sh;
        in[2].y = (short)(w2 >> 4) >> sh;
        gte_stsz3c(sz);
        vp += 3;
        out += 3;
        in[2].z = (short)(w2 >> 14) >> sh;
        depth[0] = sz[0];
        depth[1] = sz[1];
        depth[2] = sz[2];
        depth += 3;
    }
    out = g_meshScreenXY;
    depth = g_meshDepths;
    if (flags & MODEL_DRAW_SHARED_VERTICES) {
        /* For corners shared with the parent part, the top bits of the vertex color say whether to save the
           projected corner in one of the shared places (counted down from 126) or to take it from one. */
        vp = (uint32_t *)(modelData + mesh[5]);
        for (n = 0; n < nv; n++) {
            w0 = *vp++ >> 24;
            if (w0 & 0xc0) {
                if ((w0 & 0xc0) == 0x80) {
                    CopyScreenPoint(out + 126 - (w0 & 0x3f), &out[n]); /* frame interpolation */
                } else if ((w0 & 0xc0) == 0xc0) {
                    CopyScreenPoint(&out[n], out + 126 - (w0 & 0x3f)); /* frame interpolation */
                }
            }
        }
    }
    g_modelVertexColors = (uint32_t *)(modelData + mesh[4]);
    sh = hdr & 0xff;
    polygon = (MeshPolygon *)(modelData + mesh[1]);
    command = (flags & MODEL_DRAW_SEMI_TRANSPARENT) | GPU_GOURAUD_TEXTURED_TRIANGLE_COLOR;
    for (; sh != 0; polygon++) {
        nv = polygon->info;
        w0 = nv & 0x7f;
        w1 = nv >> 7 & 0x7f;
        w2 = nv >> 14 & 0x7f;
        gte_ldsxy3(out[w0], out[w1], out[w2]);
        gte_nclip();
        sh--;
        gte_stopz(&n);
        if (n > 0) {
            n = nv >> 28 & 3;
            packet = (MapTileQuadPacket *)g_nextPacket;
            g_nextPacket = (uint32_t *)((MapTileTrianglePacket *)packet + 1);
            gte_stsxy3_gt3(packet);
            gte_ldsz3(depth[w0], depth[w1], depth[w2]);
            flags |= MODEL_DRAW_VERTEX_COLORS;
            if ((flags & 3) != 1) {
                flags &= ~MODEL_DRAW_VERTEX_COLORS;
            }
            if (nv & MESH_POLYGON_NO_VERTEX_COLORS) {
                flags &= ~MODEL_DRAW_VERTEX_COLORS;
            }
            gte_avsz3_b();
            if ((int)flags < 0) {
                packet->vertex[0].color = g_modelVertexColors[w0] | command;
                packet->vertex[1].color = g_modelVertexColors[w1];
                packet->vertex[2].color = g_modelVertexColors[w2];
            } else {
                packet->vertex[0].color = g_modelDefaultColor | command;
                packet->vertex[1].color = g_modelDefaultColor;
                packet->vertex[2].color = g_modelDefaultColor;
            }
            gte_stotz(&otz);
            if ((nv & MESH_POLYGON_NEARER) && otz >= 1 << g_mapScaleShift) {
                otz -= 1 << g_mapScaleShift;
            }
            vp = ot + otz - g_modelDepthStart;
            packet->tag = *vp | 0x9000000;
            *vp = PACKET_LINK(packet);
            packet->vertex[0].uv =
                (textures[n] & 0xffff0000) | (polygon->uv[0] + g_modelExtraUvOffset) | (flags & MODEL_DRAW_FOG_LEVEL);
            packet->vertex[1].uv = ((textures[n] + g_modelExtraTpage) << 16) | (polygon->uv[1] + g_modelExtraUvOffset) |
                                   (flags & MODEL_DRAW_BLEND_MODE);
            packet->vertex[2].uv = polygon->uv[2] + g_modelExtraUvOffset;
        }
    }
    sh = hdr >> 8 & 0xff;
    command = (flags & MODEL_DRAW_SEMI_TRANSPARENT) | GPU_GOURAUD_TEXTURED_QUAD_COLOR;
    polygon = (MeshPolygon *)(modelData + mesh[2]);
    for (; sh != 0; polygon++) {
        nv = polygon->info;
        w0 = nv & 0x7f;
        w1 = nv >> 7 & 0x7f;
        w2 = nv >> 14 & 0x7f;
        gte_ldsxy3(out[w0], out[w1], out[w2]);
        hdr = nv >> 21 & 0x7f;
        if ((nv & MESH_POLYGON_NEARER) == 0) {
            gte_nclip_b();
            sh--;
            gte_stopz(&n);
            if (n <= 0) {
                continue;
            }
        } else {
            sh--;
        }
        n = nv >> 28 & 3;
        packet = (MapTileQuadPacket *)g_nextPacket;
        g_nextPacket = (uint32_t *)(packet + 1);
        gte_stsxy3_gt4(packet);
        CopyScreenPoint(&packet->vertex[3].xy, &out[hdr]); /* frame interpolation */
        gte_ldsz4(depth[w0], depth[w1], depth[w2], depth[hdr]);
        flags |= MODEL_DRAW_VERTEX_COLORS;
        if ((flags & 3) != 1) {
            flags &= ~MODEL_DRAW_VERTEX_COLORS;
        }
        if (nv & MESH_POLYGON_NO_VERTEX_COLORS) {
            flags &= ~MODEL_DRAW_VERTEX_COLORS;
        }
        gte_avsz4_b();
        if ((int)flags < 0) {
            packet->vertex[0].color = g_modelVertexColors[w0] | command;
            packet->vertex[1].color = g_modelVertexColors[w1];
            packet->vertex[2].color = g_modelVertexColors[w2];
            packet->vertex[3].color = g_modelVertexColors[hdr];
        } else {
            packet->vertex[0].color = g_modelDefaultColor | command;
            packet->vertex[1].color = g_modelDefaultColor;
            packet->vertex[2].color = g_modelDefaultColor;
            packet->vertex[3].color = g_modelDefaultColor;
        }
        gte_stotz(&otz);
        if ((nv & MESH_POLYGON_NEARER) && otz >= 1 << g_mapScaleShift) {
            otz -= 1 << g_mapScaleShift;
        }
        vp = ot + otz - g_modelDepthStart;
        packet->tag = *vp | 0xc000000;
        *vp = PACKET_LINK(packet);
        packet->vertex[0].uv =
            (textures[n] & 0xffff0000) | (polygon->uv[0] + g_modelExtraUvOffset) | (flags & MODEL_DRAW_FOG_LEVEL);
        packet->vertex[1].uv = ((textures[n] + g_modelExtraTpage) << 16) | (polygon->uv[1] + g_modelExtraUvOffset) |
                               (flags & MODEL_DRAW_BLEND_MODE);
        packet->vertex[2].uv = polygon->uv[2] + g_modelExtraUvOffset;
        packet->vertex[3].uv = polygon->uv[3] + g_modelExtraUvOffset;
    }
}
