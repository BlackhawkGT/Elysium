#include "model_drawing_work.h"
#include "pose.h"
#include "ps1_libgte.h"
#include "hit_sphere.h"
#include "hit_sphere_pairs.h"
#include "player_weapon_aim_views.h"
#include "flag_names.h"
#include "collision_state.h"
#include "model_drawing.h"
#include "mesh.h"
#include "map_tile_work.h"
#include "animation_playback.h"
#include "colors.h"
#include "model_part_group.h"
#include "screen_fade_tasks.h"
#include "sky_effects.h"
#include <INLINE_C.H>
#include "entity_model_parts.h"

/* 0x800434A0 */
uint32_t CombineHitSphereDamage(HitSphere *sphere, HitSphere *other, uint32_t attack)
{
    int levelDifference;
    uint32_t damage;
    uint32_t otherDamage;
    damage = attack & 0xfff;
    otherDamage = other->attack & 0xfff;
    if ((sphere->id & HIT_COMPARE_STRENGTH) != 0 && (other->id & HIT_COMPARE_STRENGTH) != 0) {
        /* Strength occupies bits 9 through 11 of the sphere shape. */
        levelDifference = (int)((sphere->shape & 0xe00) - (other->shape & 0xe00));
        levelDifference >>= 9;
        if (levelDifference <= 1) {
            if (levelDifference >= -1) {
                attack |= 0x2000000;
            } else {
                attack |= 0x4000000;
                if (levelDifference < -3) {
                    otherDamage <<= 1;
                }
            }
        } else {
            attack |= 0x1000000;
            otherDamage = 0;
        }
    } else if ((other->id & HIT_CLASS_MASK) == 0) {
        otherDamage = 0;
    }
    damage += otherDamage;
    if (damage > 4095) {
        damage = 4095;
    }
    return attack & 0xfffff000 | damage;
}

#define NEARBY_HIT_SPHERE_RANGE_SQUARED (3200 * 3200)
/* The projected screen point and the spots this function keeps, in fast memory. */
typedef struct HitScreenPoint {
    int16_t x, y;
} HitScreenPoint;
#define screenPoint (*(HitScreenPoint *)FAST_MEMORY(0x1F800120))
#define targetSpot (*(WeaponAimPoint *)FAST_MEMORY(0x1F800128))
#define nearestOnScreenSpot (*(WeaponAimPoint *)FAST_MEMORY(0x1F800130))
#define nearestInRangeSpot (*(WeaponAimPoint *)FAST_MEMORY(0x1F800138))
#define mostCenteredSpot (*(WeaponAimPoint *)FAST_MEMORY(0x1F800140))

/* 0x8004356C */
void UpdateLockOnTargets(uint32_t sphereCount, uint32_t mask)
{
    Player *player = &g_player;
    int targetCount;
    int dangerNearby;
    uint32_t nearestDistance;
    uint32_t onScreenDistance;
    uint32_t inRangeDistance;
    uint32_t centerDistance;
    int z;
    HitSphere *nearestOnScreen;
    HitSphere *nearestInRange;
    uint32_t centeredIndex;
    HitSphere *nearest;
    int counted;
    uint32_t previousIndex;
    int playerX;
    int playerZ;
    HitSphere *sphere;
    uint32_t distanceSquared;
    uint32_t sphereFlags;
    int danger;
    uint32_t offCenterSquared;
    int dx;
    int dz;
    int offsetX;
    int offsetY;
    HitRecord *hit;

    playerX = player->position.components.x.parts.units;
    playerZ = player->position.components.z.parts.units;
    sphere = g_hitSpheres;
    nearestDistance = 0xffffffff;
    centerDistance = 0xffffffff;
    inRangeDistance = 0xffffffff;
    onScreenDistance = 0xffffffff;
    centeredIndex = 0;
    dangerNearby = 0;
    nearest = 0;
    nearestInRange = 0;
    nearestOnScreen = 0;
    gte_SetRotMatrix(&g_viewMatrix);
    gte_SetTransMatrix(&g_viewMatrix);
    previousIndex = player->previousLockOnIndex;
    targetCount = 0;
    if (player->lockOnTarget == 0) {
        while (sphereCount-- > 0) {
            danger = 0;
            sphereFlags = sphere->id;
            counted = 0;
            if ((sphere->shape & HIT_CAPSULE) == 0) {
                targetSpot = *(WeaponAimPoint *)sphere;
            } else {
                targetSpot.x = (sphere[0].x + sphere[1].x) >> 1;
                targetSpot.y = (sphere[0].y + sphere[1].y) >> 1;
                targetSpot.z = (sphere[0].z + sphere[1].z) >> 1;
                sphere++;
                sphereCount--;
            }
            if (g_hitClassCollisions[(mask >> 21) & (sphereFlags >> 21)] & 0x40) {
                dx = targetSpot.x - playerX;
                dz = targetSpot.z - playerZ;
                dx *= dx;
                dz *= dz;
                distanceSquared = dx + dz;
                if (distanceSquared < nearestDistance) {
                    nearestDistance = distanceSquared;
                    nearest = sphere;
                }
                if (distanceSquared < NEARBY_HIT_SPHERE_RANGE_SQUARED &&
                    (sphere->attack & HIT_NO_DANGER_WARNING) == 0) {
                    danger = 1;
                }
                if ((sphereFlags & HIT_NO_LOCK_ON) == 0) {
                    if (distanceSquared < 13312 * 13312) {
                        gte_ldv0(&targetSpot);
                        gte_rtps();
                        gte_stsxy(&screenPoint);
                        gte_stflg(&z);
                        if (z >= 0 && (uint16_t)screenPoint.x < 320) {
                            if (distanceSquared < onScreenDistance) {
                                targetCount++;
                                counted = 1;
                                if (previousIndex != sphereFlags >> 24) {
                                    onScreenDistance = distanceSquared;
                                    nearestOnScreen = sphere;
                                    nearestOnScreenSpot = targetSpot;
                                    player->lockOnSoundTimer = 8;
                                }
                            }
                            offsetX = screenPoint.x - 160;
                            offsetY = screenPoint.y - 60;
                            offsetX *= offsetX;
                            offsetY *= offsetY;
                            offCenterSquared = offsetX + offsetY;
                            if (offCenterSquared < centerDistance) {
                                centerDistance = offCenterSquared;
                                centeredIndex = sphereFlags >> 24;
                                mostCenteredSpot = targetSpot;
                            }
                            danger = 0;
                        }
                        if (distanceSquared < NEARBY_HIT_SPHERE_RANGE_SQUARED && distanceSquared < inRangeDistance) {
                            if (counted == 0)
                                targetCount++;
                            if (previousIndex != sphereFlags >> 24) {
                                inRangeDistance = distanceSquared;
                                nearestInRange = sphere;
                                nearestInRangeSpot = targetSpot;
                                player->lockOnSoundTimer = 8;
                            }
                        }
                    }
                } else {
                    gte_ldv0(&targetSpot);
                    gte_rtps();
                    gte_stsxy(&screenPoint);
                    gte_stflg(&z);
                    if (z >= 0 && (uint16_t)screenPoint.x < 320)
                        danger = 0;
                }
            }
            dangerNearby |= danger;
            sphere++;
        }
        if (targetCount < 2)
            player->lastLockOnTarget = 0;
    } else {
        while (sphereCount-- > 0) {
            danger = 0;
            sphereFlags = sphere->id;
            if ((sphere->shape & HIT_CAPSULE) == 0) {
                targetSpot = *(WeaponAimPoint *)sphere;
            } else {
                targetSpot.x = (sphere[0].x + sphere[1].x) >> 1;
                targetSpot.y = (sphere[0].y + sphere[1].y) >> 1;
                targetSpot.z = (sphere[0].z + sphere[1].z) >> 1;
                sphere++;
                sphereCount--;
            }
            if (g_hitClassCollisions[(mask >> 21) & (sphereFlags >> 21)] & 0x40) {
                dx = targetSpot.x - playerX;
                dz = targetSpot.z - playerZ;
                dx *= dx;
                dz *= dz;
                distanceSquared = dx + dz;
                if (distanceSquared < nearestDistance) {
                    nearestDistance = distanceSquared;
                    nearest = sphere;
                }
                if (distanceSquared < NEARBY_HIT_SPHERE_RANGE_SQUARED &&
                    (sphere->attack & HIT_NO_DANGER_WARNING) == 0) {
                    danger = 1;
                }
                if ((sphereFlags & HIT_NO_LOCK_ON) == 0) {
                    gte_ldv0(&targetSpot);
                    gte_rtps();
                    gte_stsxy(&screenPoint);
                    if (sphereFlags >> 24 == player->lockOnIndex) {
                        hit = (HitRecord *)((uintptr_t)HitRecordAt(sphere->id & 0x7ffff));
                        hit->flags |= HIT_LOCKED_ON;
                        if ((uint16_t)screenPoint.x < 320 && (uint16_t)screenPoint.y < 240 &&
                            distanceSquared < onScreenDistance) {
                            onScreenDistance = distanceSquared;
                            nearestOnScreen = sphere;
                            nearestOnScreenSpot = targetSpot;
                        }
                        if (distanceSquared < inRangeDistance) {
                            inRangeDistance = distanceSquared;
                            nearestInRange = sphere;
                            nearestInRangeSpot = targetSpot;
                        }
                    }
                    if ((uint16_t)screenPoint.x < 320 && (uint16_t)screenPoint.y < 240) {
                        offsetX = screenPoint.x - 160;
                        offsetY = screenPoint.y - 60;
                        offsetX *= offsetX;
                        offsetY *= offsetY;
                        offCenterSquared = offsetX + offsetY;
                        if (offCenterSquared < centerDistance) {
                            centeredIndex = sphereFlags >> 24;
                            centerDistance = offCenterSquared;
                            mostCenteredSpot = targetSpot;
                        }
                        danger = 0;
                    }
                } else {
                    gte_ldv0(&targetSpot);
                    gte_rtps();
                    gte_stsxy(&screenPoint);
                    if ((uint16_t)screenPoint.x < 320 && (uint16_t)screenPoint.y < 240)
                        danger = 0;
                }
            }
            dangerNearby |= danger;
            sphere++;
        }
    }
    if (nearestOnScreen != 0) {
        player->lockOnIndex = nearestOnScreen->id >> 24;
        PLAYER_AIM_DATA(player)->targeting.lockOnAimPoint = nearestOnScreenSpot;
    } else if (nearestInRange != 0) {
        player->lockOnIndex = nearestInRange->id >> 24;
        PLAYER_AIM_DATA(player)->targeting.lockOnAimPoint = nearestInRangeSpot;
    } else {
        player->lockOnTarget = 0;
        *(uint32_t *)&player->lockOnIndex = 0;
    }
    if (player->lockOnTarget != 0) {
        player->lastLockOnTarget = player->lockOnTarget;
        *(uint16_t *)&player->previousLockOnIndex = *(uint16_t *)&player->lockOnIndex;
    }
    player->nearbyTargetIndex = centeredIndex;
    PLAYER_AIM_DATA(player)->targeting.nearbyAimPoint = mostCenteredSpot;
    if (nearest != 0) {
        hit = (HitRecord *)((uintptr_t)HitRecordAt(nearest->id & 0x7ffff));
        hit->flags |= HIT_NEAREST_TARGET;
    }
    if (dangerNearby == 0) {
        g_dangerWarning = 0;
    } else if (g_dangerWarning == 0) {
        g_dangerWarning = 1;
    }
}

/* 0x800266E8 */
void DrawMenuActors(void)
{
    Actor *actor;
    uint8_t *modelData;
    int i;
    if (g_screenWipeActive == 0) {
        modelData = g_modelData;
        i = 8;
        do {
            i--;
            actor = &g_menuActors[i];
            if (((signed char)actor->flags & actor->engineFlags & ENGINE_DRAW) != 0) {
                DrawActorModel(actor, modelData);
            }
        } while (i != 0);
    }
}

/* 0x800243E4 */
void DrawEntities(void)
{
    uint8_t *modelData;
    Actor *actor;
    Model *model;
    Effect *effect;
    SceneObject *object;
    int i;

    if (g_screenWipeActive == 0) {
        modelData = g_modelData;
        i = 24;
        do {
            i--;
            actor = &g_actors[i];
            if (((signed char)actor->flags & actor->engineFlags & ENGINE_DRAW) != 0)
                DrawActorModel(actor, modelData);
        } while (i != 0);
        i = 64;
        do {
            i--;
            model = &g_models[i];
            if (((signed char)model->flags & model->engineFlags & ENGINE_DRAW) != 0)
                DrawSimpleModel(model, modelData);
        } while (i != 0);
        i = 16;
        do {
            i--;
            effect = &g_effects[i];
            if (((signed char)effect->flags & effect->engineFlags & 6) == 6)
                DrawSimpleModel((Model *)effect, modelData);
        } while (i != 0);
        i = 32;
        do {
            i--;
            object = &g_objects[i];
            if (((signed char)object->flags & object->engineFlags & 6) == 6)
                DrawSimpleModel((Model *)object, modelData);
        } while (i != 0);
    }
}

void DrawMesh(uint32_t *mesh, uint8_t *modelData, uint32_t *textures);
void DrawMeshWithFog(uint32_t *mesh, uint8_t *modelData, uint32_t *textures);

/* 0x80024544 */
void DrawActorModel(Actor *actor, uint8_t *modelData)
{
    /* x, y and z hold the position, then the detail distances and the tint; partCode, k and flags are also reused in
       the loop. */
    int depth;
    ModelPartGroup *partGroup;
    int i;
    VECTOR partTranslation;
    SVECTOR sv;
    ScreenPoint screen;
    short x;
    short y;
    uint16_t z;
    uint8_t flags;
    uint8_t *model;
    int k;
    int partCode;
    partGroup = 0;
    gte_SetRotMatrix(&g_viewMatrix);
    gte_SetTransVector(g_mapViewTranslation);
    x = actor->position.components.x.parts.units;
    y = actor->position.components.y.parts.units;
    z = actor->position.components.z.parts.units;
    sv.x = x;
    sv.y = y;
    sv.z = z;
    gte_ldv0(&sv);
    x = actor->lowDetailDistance;
    y = actor->mediumDetailDistance;
    gte_rtps_b();
    z = actor->tint;
    flags = actor->flags;
    gte_stsxy(&screen);
    gte_stszotz(&depth);
    if (((flags & ENTITY_DRAWN_OFF_SCREEN) && depth < ViewDistance(g_drawDistance)) || /* farther view */
        (depth <= ViewDistance(g_drawDistance) && depth >= 16 && IN_WIDE_RANGE(screen.x, 352, 1024) && /* farther view */ /* widescreen */
         (uint16_t)(screen.y + 136) <= 1024)) {
        flags &= ENTITY_FOG_MODE;
        if (flags != ENTITY_NO_FOG) {
            g_modelWork.drawFlags.signedValue = g_mapFogLevels[(depth < g_drawDistance ? depth : g_drawDistance) >> 7]; /* farther view */
            if (flags != ENTITY_FULL_FOG) {
                if (g_modelWork.drawFlags.signedValue != 0) {
                    g_modelWork.drawFlags.signedValue--;
                }
                g_modelWork.drawFlags.signedValue >>= 1;
            }
            g_modelWork.drawFlags.signedValue <<= 16;
            if (flags != ENTITY_FOG_MODE || (g_modelWork.drawFlags.signedValue & MODEL_DRAW_FOG_LEVEL) == 0) {
                g_modelWork.drawFlags.signedValue |= 1;
            }
        } else {
            g_modelWork.drawFlags.signedValue = 1;
        }
        /* depth becomes the number of parts to draw. */
        if (depth > DetailDistance(x)) { /* farther view */
            model = modelData + ((int *)actor->model)[3]; /* low-detail mesh */
            depth = actor->lowPartCount;
            g_modelVertexColors = (uint32_t *)actor->vertexColors[2];
        } else if (depth > DetailDistance(y)) { /* farther view */
            model = modelData + ((int *)actor->model)[2]; /* medium-detail mesh */
            depth = actor->mediumPartCount;
            g_modelVertexColors = (uint32_t *)actor->vertexColors[1];
        } else {
            model = modelData + ((int *)actor->model)[1]; /* high-detail mesh */
            depth = actor->partCount;
            g_modelVertexColors = (uint32_t *)actor->vertexColors[0];
        }
        g_modelDefaultColor = (z & 0x1f) << 3 | (z & 0x3e0) << 6 | (z & 0x7c00) << 9;
        flags = actor->transparency;
        if ((flags & 1) == 0) {
            g_modelWork.drawFlags.signedValue |= flags << 20;
        }
        for (i = 0; i < depth; i++) {
            partCode = actor->parts[i].joint;
            k = partCode & 3;
            if (k == 0 || i != partCode) {
                partGroup = GetModelPartGroup(actor, partCode >> 2);
            }
            if (((signed char)actor->parts[i].display & PART_HIDDEN) == 0) {
                if (actor->parts[i].display & 0x40) {
                    g_modelWork.drawFlags.signedValue |= MODEL_DRAW_SHARED_VERTICES;
                } else {
                    g_modelWork.drawFlags.signedValue &= ~MODEL_DRAW_SHARED_VERTICES;
                }
                gte_SetRotMatrix(&g_viewMatrix);
                gte_ldclmv(&partGroup->matrices[k].rotation[0][0]);
                gte_rtir();
                gte_stclmv(&g_modelViewMatrix.rotation[0][0]);
                gte_ldclmv(&partGroup->matrices[k].rotation[0][1]);
                gte_rtir();
                gte_stclmv(&g_modelViewMatrix.rotation[0][1]);
                gte_ldclmv(&partGroup->matrices[k].rotation[0][2]);
                gte_rtir();
                gte_stclmv(&g_modelViewMatrix.rotation[0][2]);
                gte_SetRotMatrix(&g_viewMatrix);
                gte_ldv0(&partGroup->positions[k]);
                gte_rtv0();
                gte_stlvnl(&partTranslation);
                g_modelViewMatrix.translation[0] = g_viewMatrix.translation[0] + partTranslation.x;
                g_modelViewMatrix.translation[1] = g_viewMatrix.translation[1] + partTranslation.y;
                g_modelViewMatrix.translation[2] = g_viewMatrix.translation[2] + partTranslation.z;
                gte_SetRotMatrix(&g_modelViewMatrix);
                gte_SetTransMatrix(&g_modelViewMatrix);
                if (z == 0) {
                    x = partGroup->positions[k].blend;
                    g_modelDefaultColor = (x & 0x1f) << 3 | (x & 0x3e0) << 6 | (x & 0x7c00) << 9;
                }
                if (g_modelDefaultColor != COLOR_NEUTRAL) {
                    g_modelWork.drawFlags.signedValue |= MODEL_DRAW_TINTED;
                } else {
                    g_modelWork.drawFlags.signedValue &= ~MODEL_DRAW_TINTED;
                }
                if (flags & 1) {
                    g_modelWork.drawFlags.signedValue &= ~(MODEL_DRAW_BLEND_MODE | MODEL_DRAW_SEMI_TRANSPARENT);
                    g_modelWork.drawFlags.signedValue |= (partGroup->scales[k] >> 24) << 20;
                }
                k = actor->parts[i].display & 3;
                if (k) {
                    partCode = actor->faceTextures[k - 1];
                    g_modelExtraUvOffset = partCode;
                    g_modelExtraTpage = (partCode >> 30) & 3;
                } else {
                    g_modelExtraUv = 0;
                }
                ADD_FI_ACTOR_PART(actor, model, modelData, partGroup, i); /* frame interpolation */
                if ((g_mapFlags & 1) == 0 || (actor->flags & ENTITY_NO_FOG) != 0) {
                    DrawMesh((uint32_t *)model, modelData, actor->meshTextures);
                } else {
                    DrawMeshWithFog((uint32_t *)model, modelData, actor->meshTextures);
                }
            }
            g_modelVertexColors += model[2];
            model += 16;
            HOOK_FI_ACTOR_MODEL(actor, i, depth); /* frame interpolation */
        }
    }
}

/* 0x80024C58 */
void DrawMesh(uint32_t *mesh, uint8_t *modelData, uint32_t *textures)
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
    uint32_t mask;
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
    ot = g_orderingTable;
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
        vp = g_modelVertexColors;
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
    sh = hdr & 0xff;
    polygon = (MeshPolygon *)(modelData + mesh[1]);
    command = (flags & MODEL_DRAW_SEMI_TRANSPARENT) | GPU_GOURAUD_TEXTURED_TRIANGLE_COLOR;
    for (; sh != 0; polygon++) {
        nv = polygon->info;
        w0 = nv & 0x7f;
        w1 = nv >> 7 & 0x7f;
        w2 = nv >> 14 & 0x7f;
        gte_ldsxy3(out[w0], out[w1], out[w2]);
        mask = 0xffffff;
        gte_nclip_b();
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
                packet->vertex[0].color = (g_modelVertexColors[w0] & mask) | command;
                packet->vertex[1].color = g_modelVertexColors[w1] & mask;
                packet->vertex[2].color = g_modelVertexColors[w2] & mask;
            } else {
                packet->vertex[0].color = g_modelDefaultColor | command;
                packet->vertex[1].color = g_modelDefaultColor;
                packet->vertex[2].color = g_modelDefaultColor;
            }
            gte_stotz(&otz);
            if ((nv & MESH_POLYGON_NEARER) && otz >= 1 << g_mapScaleShift) {
                otz -= 1 << g_mapScaleShift;
                HookDecalPacket(packet, 4 << g_mapScaleShift); /* frame interpolation */
            }
            vp = ot + otz;
            packet->tag = *vp | 0x9000000;
            *vp = PACKET_LINK(packet) & mask;
            packet->vertex[0].uv =
                (textures[n] & 0xffff0000) | (polygon->uv[0] + g_modelExtraUvOffset) | (flags & MODEL_DRAW_FOG_LEVEL);
            packet->vertex[1].uv = ((textures[n] + g_modelExtraTpage) << 16) | (polygon->uv[1] + g_modelExtraUvOffset) |
                                   (flags & MODEL_DRAW_BLEND_MODE);
            packet->vertex[2].uv = polygon->uv[2] + g_modelExtraUvOffset;
        }
        /* Each polygon sets the mask again, so this store does nothing. */
        mask = 0;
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
        mask = 0xffffff;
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
            packet->vertex[0].color = (g_modelVertexColors[w0] & mask) | command;
            packet->vertex[1].color = g_modelVertexColors[w1] & mask;
            packet->vertex[2].color = g_modelVertexColors[w2] & mask;
            packet->vertex[3].color = g_modelVertexColors[hdr] & mask;
        } else {
            packet->vertex[0].color = g_modelDefaultColor | command;
            packet->vertex[1].color = g_modelDefaultColor;
            packet->vertex[2].color = g_modelDefaultColor;
            packet->vertex[3].color = g_modelDefaultColor;
        }
        gte_stotz(&otz);
        if ((nv & MESH_POLYGON_NEARER) && otz >= 1 << g_mapScaleShift) {
            otz -= 1 << g_mapScaleShift;
            HookDecalPacket(packet, 4 << g_mapScaleShift); /* frame interpolation */
        }
        vp = ot + otz;
        packet->tag = *vp | 0xc000000;
        *vp = PACKET_LINK(packet) & mask;
        packet->vertex[0].uv =
            (textures[n] & 0xffff0000) | (polygon->uv[0] + g_modelExtraUvOffset) | (flags & MODEL_DRAW_FOG_LEVEL);
        packet->vertex[1].uv = ((textures[n] + g_modelExtraTpage) << 16) | (polygon->uv[1] + g_modelExtraUvOffset) |
                               (flags & MODEL_DRAW_BLEND_MODE);
        packet->vertex[2].uv = polygon->uv[2] + g_modelExtraUvOffset;
        packet->vertex[3].uv = polygon->uv[3] + g_modelExtraUvOffset;
        /* Each polygon sets the mask again, so this store does nothing. */
        mask = 0;
    }
}

/* 0x8002553C */
void DrawSimpleModel(Model *entity, uint8_t *modelData)
{
    MATRIX *matrix;
    void *model;
    int depth;
    short rx;
    short ry;
    short rz;
    VECTOR vector;
    SVECTOR sv;
    ScreenPoint screen;
    short x;
    short y;
    short z;
    uint8_t flags;
    uint8_t fogMode;
    gte_SetRotMatrix(&g_viewMatrix);
    gte_SetTransVector(g_mapViewTranslation);
    x = entity->position.components.x.parts.units;
    y = entity->position.components.y.parts.units;
    z = entity->position.components.z.parts.units;
    sv.x = x;
    sv.y = y;
    sv.z = z;
    gte_ldv0(&sv);
    matrix = &entity->matrix;
    rx = entity->rotation.pitch;
    ry = entity->rotation.heading;
    rz = entity->rotation.roll;
    gte_rtps_b();
    gte_stsxy(&screen);
    gte_stszotz(&depth);
    flags = entity->flags;
    if (IN_GAME_OR_FULL_VIEW(entity, ((flags & ENTITY_DRAWN_OFF_SCREEN) && depth < ModelTestDistance(g_drawDistance)) || /* farther view */
        (depth <= ModelTestDistance(g_drawDistance) && depth >= 16 && ModelSideTest(screen.x, 352, 1024) && /* farther view */ /* widescreen */
         (uint16_t)(screen.y + 136) <= 1024))) { /* farther view */
        fogMode = entity->flags & ENTITY_FOG_MODE;
        if (fogMode != ENTITY_NO_FOG) {
            g_modelDrawFlags = g_mapFogLevels[(depth < g_drawDistance ? depth : g_drawDistance) >> 7]; /* farther view */
            if (fogMode == 0) {
                if (g_modelDrawFlags != 0) {
                    g_modelDrawFlags--;
                }
                g_modelDrawFlags >>= 1;
            }
            g_modelDrawFlags <<= 16;
            if (fogMode != ENTITY_FOG_MODE || (g_modelDrawFlags & MODEL_DRAW_FOG_LEVEL) == 0) {
                g_modelDrawFlags |= 1;
            }
        } else {
            g_modelDrawFlags = 1;
        }
        if (depth > DetailDistance(entity->lowDetailDistance)) { /* farther view */
            model = modelData + ((int *)entity->model)[3]; /* low-detail mesh */
            g_modelVertexColors = (uint32_t *)entity->vertexColors[2];
        } else if (depth > DetailDistance(entity->mediumDetailDistance)) { /* farther view */
            model = modelData + ((int *)entity->model)[2]; /* medium-detail mesh */
            g_modelVertexColors = (uint32_t *)entity->vertexColors[1];
        } else {
            model = modelData + ((int *)entity->model)[1]; /* high-detail mesh */
            g_modelVertexColors = (uint32_t *)entity->vertexColors[0];
        }
        if (((signed char)entity->flags & ENTITY_COMBINE_MATRIX) == 0) {
            sv.x = rx;
            sv.y = ry;
            sv.z = rz;
            RotMatrixYXZ_gte(&sv, matrix);
        } else {
            sv.x = rx;
            sv.y = ry;
            sv.z = rz;
            RotMatrixYXZ_gte(&sv, &g_modelViewMatrix);
            MulMatrix(matrix, &g_modelViewMatrix);
        }
        vector.x = entity->scale.x << g_mapScaleShift;
        vector.y = entity->scale.y << g_mapScaleShift;
        vector.z = entity->scale.z << g_mapScaleShift;
        ScaleMatrix(matrix, &vector);
        sv.x = x << g_mapScaleShift;
        sv.y = y << g_mapScaleShift;
        sv.z = z << g_mapScaleShift;
        gte_SetRotMatrix(&g_viewMatrix);
        gte_ldclmv(&matrix->rotation[0][0]);
        gte_rtir();
        gte_stclmv(&g_modelViewMatrix.rotation[0][0]);
        gte_ldclmv(&matrix->rotation[0][1]);
        gte_rtir();
        gte_stclmv(&g_modelViewMatrix.rotation[0][1]);
        gte_ldclmv(&matrix->rotation[0][2]);
        gte_rtir();
        gte_stclmv(&g_modelViewMatrix.rotation[0][2]);
        gte_SetRotMatrix(&g_viewMatrix);
        gte_ldv0(&sv);
        gte_rtv0();
        gte_stlvnl(&vector);
        g_modelViewMatrix.translation[0] = g_viewMatrix.translation[0] + vector.x;
        g_modelViewMatrix.translation[1] = g_viewMatrix.translation[1] + vector.y;
        g_modelViewMatrix.translation[2] = g_viewMatrix.translation[2] + vector.z;
        gte_SetRotMatrix(&g_modelViewMatrix);
        gte_SetTransMatrix(&g_modelViewMatrix);
        x = entity->tint;
        g_modelDefaultColor = (x & 0x1f) << 3 | (x & 0x3e0) << 6 | (x & 0x7c00) << 9;
        if (g_modelDefaultColor != COLOR_NEUTRAL) {
            g_modelDrawFlags |= MODEL_DRAW_TINTED;
        } else {
            g_modelDrawFlags &= ~MODEL_DRAW_TINTED;
        }
        g_modelDrawFlags |= entity->transparency << 20;
        g_modelExtraUv = 0;
        AddFIModelPart(model, modelData, (uint8_t *)entity->meshTexturesData.meshTextures, matrix, &sv, FI_MODEL_PART_KIND(fogMode)); /* frame interpolation */
        PutBackModelMatrix(entity); /* farther view */
        if ((g_mapFlags & 1) == 0 || (fogMode & ENTITY_NO_FOG) != 0) {
            DrawMesh(model, modelData, entity->meshTexturesData.meshTextures);
        } else {
            DrawMeshWithFog(model, modelData, entity->meshTexturesData.meshTextures);
        }
        HookModelPackets(entity, fogMode != ENTITY_NO_FOG ? (g_modelDrawFlags >> 16) & 7 : -1); /* frame interpolation */
    }
}

/* 0x80025B74 */
void DrawMeshWithFog(uint32_t *mesh, uint8_t *modelData, uint32_t *textures)
{
    /* The locals are reused as in DrawMesh; in also points at the fog colors once the corners are projected. */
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
    uint32_t *texture;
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
    ot = g_orderingTable;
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
        vp = g_modelVertexColors;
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
    in = (SVECTOR *)g_meshFogColors;
    sh = hdr & 0xff;
    polygon = (MeshPolygon *)(modelData + mesh[1]);
    command = (flags & MODEL_DRAW_SEMI_TRANSPARENT) | GPU_GOURAUD_TEXTURED_TRIANGLE_COLOR;
    while (sh != 0) {
        nv = polygon->info;
        w0 = nv & 0x7f;
        w1 = nv >> 7 & 0x7f;
        w2 = nv >> 14 & 0x7f;
        gte_ldsxy3(out[w0], out[w1], out[w2]);
        gte_nclip();
        sh--;
        gte_stopz(&n);
        if (n > 0) {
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
                g_meshFogColors[0] = g_modelVertexColors[w0] & 0xffffff;
                g_meshFogColors[1] = g_modelVertexColors[w1] & 0xffffff;
                g_meshFogColors[2] = g_modelVertexColors[w2] & 0xffffff;
            } else {
                g_meshFogColors[0] = g_modelDefaultColor;
                g_meshFogColors[1] = g_modelDefaultColor;
                g_meshFogColors[2] = g_modelDefaultColor;
            }
            gte_stotz(&otz);
            if ((nv & MESH_POLYGON_NEARER) && otz >= 1 << g_mapScaleShift) {
                otz -= 1 << g_mapScaleShift;
                HookDecalPacket(packet, 4 << g_mapScaleShift); /* frame interpolation */
            }
            /* Each corner's color is faded toward the far color by that corner's own depth. */
            gte_lddp(depth[w0] >> g_mapScaleShift);
            gte_ldrgb(in);
            n = nv >> 28 & 3;
            gte_dpcs_b();
            vp = ot + otz;
            gte_strgb(in);
            packet->tag = *vp | 0x9000000;
            gte_lddp(depth[w1] >> g_mapScaleShift);
            gte_ldrgb((uint32_t *)in + 1);
            texture = (uint32_t *)(n * 4 + (uintptr_t)textures);
            packet->vertex[0].uv =
                (*texture & 0xffff0000) | (polygon->uv[0] + g_modelExtraUvOffset) | (flags & MODEL_DRAW_FOG_LEVEL);
            gte_dpcs_b();
            packet->vertex[1].uv = ((*texture + g_modelExtraTpage) << 16) | (polygon->uv[1] + g_modelExtraUvOffset) |
                                   (flags & MODEL_DRAW_BLEND_MODE);
            gte_strgb((uint32_t *)in + 1);
            packet->vertex[0].color = g_meshFogColors[0] | command;
            gte_lddp(depth[w2] >> g_mapScaleShift);
            gte_ldrgb((uint32_t *)in + 2);
            *vp = PACKET_LINK(packet);
            gte_dpcs_b();
            packet->vertex[1].color = g_meshFogColors[1];
            gte_strgb((uint32_t *)in + 2);
            packet->vertex[2].uv = polygon->uv[2] + g_modelExtraUvOffset;
            packet->vertex[2].color = g_meshFogColors[2];
        }
        polygon++;
    }
    sh = hdr >> 8 & 0xff;
    command = (flags & MODEL_DRAW_SEMI_TRANSPARENT) | GPU_GOURAUD_TEXTURED_QUAD_COLOR;
    polygon = (MeshPolygon *)(modelData + mesh[2]);
    while (sh != 0) {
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
                goto next;
            }
        } else {
            sh--;
        }
        packet = (*(MapTileQuadPacket **)&g_nextPacket)++;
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
            g_meshFogColors[0] = g_modelVertexColors[w0] & 0xffffff;
            g_meshFogColors[1] = g_modelVertexColors[w1] & 0xffffff;
            g_meshFogColors[2] = g_modelVertexColors[w2] & 0xffffff;
            g_meshFogColors[3] = g_modelVertexColors[hdr] & 0xffffff;
        } else {
            g_meshFogColors[0] = g_modelDefaultColor;
            g_meshFogColors[1] = g_modelDefaultColor;
            g_meshFogColors[2] = g_modelDefaultColor;
            g_meshFogColors[3] = g_modelDefaultColor;
        }
        gte_stotz(&otz);
        if ((nv & MESH_POLYGON_NEARER) && otz >= 1 << g_mapScaleShift) {
            otz -= 1 << g_mapScaleShift;
            HookDecalPacket(packet, 4 << g_mapScaleShift); /* frame interpolation */
        }
        gte_lddp(depth[w0] >> g_mapScaleShift);
        gte_ldrgb(in);
        n = nv >> 28 & 3;
        gte_dpcs_b();
        vp = ot + otz;
        gte_strgb(in);
        packet->tag = *vp | 0xc000000;
        gte_lddp(depth[w1] >> g_mapScaleShift);
        gte_ldrgb((uint32_t *)in + 1);
        packet->vertex[2].uv = polygon->uv[2] + g_modelExtraUvOffset;
        gte_dpcs_b();
        packet->vertex[0].uv =
            (textures[n] & 0xffff0000) | (polygon->uv[0] + g_modelExtraUvOffset) | (flags & MODEL_DRAW_FOG_LEVEL);
        gte_strgb((uint32_t *)in + 1);
        *vp = PACKET_LINK(packet);
        gte_lddp(depth[w2] >> g_mapScaleShift);
        gte_ldrgb((uint32_t *)in + 2);
        packet->vertex[0].color = g_meshFogColors[0] | command;
        gte_dpcs_b();
        packet->vertex[1].uv = ((textures[n] + g_modelExtraTpage) << 16) | (polygon->uv[1] + g_modelExtraUvOffset) |
                               (flags & MODEL_DRAW_BLEND_MODE);
        gte_strgb((uint32_t *)in + 2);
        packet->vertex[1].color = g_meshFogColors[1];
        gte_lddp(depth[hdr] >> g_mapScaleShift);
        gte_ldrgb((uint32_t *)in + 3);
        packet->vertex[2].color = g_meshFogColors[2];
        gte_dpcs_b();
        packet->vertex[3].uv = polygon->uv[3] + g_modelExtraUvOffset;
        gte_strgb((uint32_t *)in + 3);
        packet->vertex[3].color = g_meshFogColors[3];
    next:
        polygon++;
    }
}
