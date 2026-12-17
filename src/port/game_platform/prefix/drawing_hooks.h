#pragma once
/* What the game's drawing code notes for the renderer and for the frames between game frames */
#include <stddef.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif
/* The PS1 skips a triangle 1024 pixels wide or 512 tall or more. The corners' screen words lie stride words
   apart. Bit 0 is corners 0 to 2, bit 1 corners 1 to 3. */
uint32_t TrianglesLeftOut(const uint32_t *corner, size_t corners, size_t stride);
/* A model's decal lies on another of its surfaces. The PS1 puts it 1 << mapScaleShift places later in its
   drawing list (4 units of distance each), so it shows over surfaces that far in front. */
void HookDecalPacket(const void *packet, int tolerance);
/* A 3D shape with corners the game made on the screen from the ones it stored, a bit for each (the storm's
   cloud puffs). Those corners follow the stored ones, for the precise corners and between frames. */
void HookCornersMadeOnScreen(const void *packet, unsigned corners);
/* The same for corners made from one stored point, at it or pixels from it (a square around a trail's point).
   They keep its distance and lie as far from where it really lies. */
void HookCornersMadeFrom(const void *packet, unsigned corners, const void *point);
/* A quad between two stored points, corners 0 and 1 made from the first and 2 and 3 from the second */
#define HOOK_QUAD_MADE_FROM(packet, first, second)                                                                     \
    (HookCornersMadeFrom(packet, 1 << 0 | 1 << 1, first), HookCornersMadeFrom(packet, 1 << 2 | 1 << 3, second))
/* The same for corners made between two stored points, `part` of `parts` of the way from the first to the
   second (a midpoint is 1 of 2). They lie that far between where the two really lie. */
void HookCornersMadeBetween(const void *packet, unsigned corners, const void *first, const void *second, int part,
                            int parts);
/* One corner between a stored point and the one kept right after it */
#define HOOK_CORNER_BETWEEN(packet, corner, first, part, parts)                                                        \
    HookCornersMadeBetween(packet, 1 << (corner), first, (first) + 1, part, parts)
/* The same with parts the game draws at random. HookCornerPart passes each one through, across (0) or down (1) */
int HookCornerPart(int axis, int part);
void HookCornersMadeBetweenParts(const void *packet, unsigned corners, const void *first, const void *second,
                                 int parts);
/* A point the game made on the screen from a stored one, pixels from it, counts as stored where it is kept, and
   lies as far from where that point really lies */
void HookScreenPointMadeFrom(const void *made, const void *point);
/* The game moved a stored point on the screen where it is kept, so where it really lies moves as far */
void HookScreenPointMoved(const void *point);
/* A shape or a queued glow the game lays out on the screen, not in the world. Between frames a glow goes between its
   places on the screen and a shape stays where its frame puts it. */
void HookFixedOnScreen(const void *shape);
/* The model drawers (DrawActorModel, DrawSimpleModel, DrawPlayerModel) note each part before drawing it, and
   HookModelPackets ends the model with its owner and fog step (-1 without fog). */
enum { MODEL_PART_MESH, MODEL_PART_FOGGED_MESH, MODEL_PART_PLAYER };
void AddFIModelPart(const void *mesh, const void *modelData, const void *textures, const void *turn, const void *place,
                    int kind);
void HookModelPackets(const void *owner, int fogStep);
#define FI_MODEL_PART_KIND(fogFlags)                                                                                   \
    ((g_mapFlags & 1) == 0 || ((fogFlags) & 0x20) != 0 ? MODEL_PART_MESH : MODEL_PART_FOGGED_MESH)
/* The part's joint says which of its group's matrices it has */
#define ADD_FI_ACTOR_PART(actor, model, modelData, partGroup, part)                                                    \
    AddFIModelPart(model, modelData, (actor)->meshTextures,                                                            \
                   (partGroup)->matrices[(actor)->parts[part].joint & 3].rotation,                                     \
                   &(partGroup)->positions[(actor)->parts[part].joint & 3], FI_MODEL_PART_KIND((actor)->flags))
/* A part of MegaMan's model, with the matrix and the place of its mesh part `part` */
#define ADD_FI_PLAYER_PART(player, model, modelData, textures, part)                                                   \
    AddFIModelPart(model, modelData, textures, (player)->partMatrices[part].rotation,                                  \
                   &(player)->partPositions[part], MODEL_PART_PLAYER)
/* The end of an actor's model, when part `last` is its last of `count` */
#define HOOK_FI_ACTOR_MODEL(actor, last, count)                                                                        \
    ((last) + 1 == (count) ? HookModelPackets(actor, ((actor)->flags & 0x30) != 0x20 ? (g_modelDrawFlags >> 16) & 7 : -1)\
                           : (void)0)
/* FI_MAP_TILE notes a ground tile around its drawer, and the piece drawers note each map piece before its
   strips. EndFIMapItem follows either. */
enum {
    MAP_DRAW_TILE = 1,          /* a ground tile, else a map piece */
    MAP_DRAW_NEAR = 2,          /* a tile near the camera, which is split when it is big on the screen */
    MAP_DRAW_FOGGED = 4,        /* the depth cue moves its colors toward the far color */
    MAP_DRAW_COLOR_HOOK = 8,    /* g_mapTileColorAdjust changes its colors first */
    MAP_DRAW_LIST = 16,         /* a piece's polygon list, its most detailed mesh */
    MAP_DRAW_PLAYER_BOX = 32,   /* a list that finds the polygons hiding MegaMan by their box on the screen */
    MAP_DRAW_QUARTERS = 64      /* a list that cuts big near polygons into quarters, whatever the strip says */
};
void BeginFIMapTile(int cellX, int cellZ, int attr, int kind);
void BeginFIMapPiece(const void *strips, int kind);
void EndFIMapItem(void);
/* The drawers take the attribute as a short */
#define FI_MAP_TILE(draw, cellX, cellZ, attr, kind)                                                                    \
    (BeginFIMapTile(cellX, cellZ, (short)(attr), kind), draw(cellX, cellZ, attr), EndFIMapItem())
/* A map polygon's corners copied into its packet with where they really lie, from the 4 it stored in a row or
   by g_tileSplitCornerIndex for a split polygon */
#define COPY_MAP_CORNER(packet, k, corners, index)                                                                     \
    CopyScreenPoint(&PACKED_TILE_FIELD(packet, vertex[k].xy), (corners) + (index))
#define COPY_MAP_QUAD_CORNERS(packet, corners)                                                                         \
    (COPY_MAP_CORNER(packet, 0, corners, 0), COPY_MAP_CORNER(packet, 1, corners, 1),                                   \
     COPY_MAP_CORNER(packet, 2, corners, 2), COPY_MAP_CORNER(packet, 3, corners, 3))
#define COPY_SPLIT_TRIANGLE_CORNERS(packet, corners)                                                                   \
    (COPY_MAP_CORNER(packet, 0, corners, g_tileSplitCornerIndex(0)),                                                     \
     COPY_MAP_CORNER(packet, 1, corners, g_tileSplitCornerIndex(1)),                                                     \
     COPY_MAP_CORNER(packet, 2, corners, g_tileSplitCornerIndex(2)))
#define COPY_SPLIT_QUAD_CORNERS(packet, corners)                                                                       \
    (COPY_SPLIT_TRIANGLE_CORNERS(packet, corners), COPY_MAP_CORNER(packet, 3, corners, g_tileSplitCornerIndex(3)))
/* The screen ripple (DrawScrollingScreenWave and DrawScrollingScreenWaveWithShift) as one command, where the
   PS1 redraws the frame with 480 one-line sprites. A tint of 128 leaves a color as it is. */
void LinkScreenRipple(int byFactor, int amount, uint32_t tint, uint8_t *scroll);
#define SCREEN_RIPPLE_MARK 0x15000000u
/* Set when the amount, in the mark's low byte, multiplies the wave instead of shifting it */
#define SCREEN_RIPPLE_BY_FACTOR 0x100u
/* DrawBackgroundLayers notes each sky layer before drawing it */
void BeginFIBackgroundLayer(const void *layer);
void EndFIBackgroundLayer(void);
/* The sky's color gradient (DrawBackgroundGradient), before and after its bands */
void BeginFIGradient(const void *colors, int y);
void EndFIGradient(void);
/* The rainbow (Rainbow_Draw), before and after its arcs */
void BeginFIRainbow(const void *rainbow, const void *place, int playerHeight);
void EndFIRainbow(void);
/* The sub-screen's background (DrawScrollingBackground), before and after it */
void BeginFIScrollingBackground(unsigned counter, unsigned ticks);
void EndFIScrollingBackground(void);
/* A strip of texture `owner` scrolls by copies, noted each frame whether the game copies it then or not. The window
   at (fromX, fromY) goes to (toX, toY), counter >> shift rows in, and is copied when counter is a multiple of 1 <<
   shift. */
void FIScrolledCopy(const void *owner, int fromX, int fromY, int toX, int toY, int width, int height, unsigned counter,
                    int shift, int period);
/* The same for a strip whose own rows go round, copied so that row counter >> shift comes first */
void FIRotatedCopy(const void *owner, int fromX, int fromY, int toX, int toY, int width, int height, unsigned counter,
                   int shift);
/* A rectangle copied up by its own height, repeating every `period` rows */
#define FI_SCROLLED_RECT(owner, rect, period)                                                                          \
    FIScrolledCopy(owner, (rect).x, (rect).y, (rect).x, (rect).y - (rect).h, (rect).w, (rect).h, 0, 0, period)
/* The two palette strips as uploaded for the frame (lines 240 and 496), the first one null when it wasn't */
void FIPaletteStrips(const void *first, const void *second);
/* The colors palette fade unit `fade` writes this frame (PaletteFade_BlendKeys), `rows` rows of 16 colors from staging
   row `row` on, each blend / 4096 of the way from `from` to `to` */
void FIPaletteFade(const void *fade, int row, int rows, const void *from, const void *to, unsigned blend);
/* Around a minimap drawer's run (DrawHud) */
void BeginMinimapMotion(uint32_t *table_place, void (*drawer)(), int x);
void EndMinimapMotion(void);
/* A drawing area a minimap drawer asks SetDrawArea for, the first of which is the minimap's window */
void MinimapDrawArea(int x, int width);
/* How the minimap's drawer scrolls it this game frame, by MegaMan's place in the map's pixels. Between game frames it
   goes by his place in the frame. */
void MinimapScroll(int shift, int offset_x, int offset_y, int low_x, int high_x, int low_y, int high_y);
/* The minimap's pieces from `packet` on until the next BeginMinimapPart or EndMinimapPart, the map's, which
   move with its scroll, or with `arrow` MegaMan's arrow */
void BeginMinimapPart(const void *packet, int arrow);
void EndMinimapPart(const void *packet);
/* The snow or rain (WeatherParticles_MoveAndDraw), before its particles, at each particle, and after them */
void BeginFIWeather(const void *weather);
void AddFIWeatherParticle(int index, const int16_t *particle);
/* The particle AddFIWeatherParticle gets next starts over somewhere else (WeatherParticles_RandomizeScreenPoint) */
void FIWeatherParticleStarted(void);
void EndFIWeather(void);
/* The snowstorm's overlay (UpdateSnowstormOverlay), before and after its squares */
void BeginFISnowstorm(const void *overlay, int x, int y, int amp, int middle_shade, int variant, int place);
void EndFISnowstorm(void);
/* The spinning wipe (DrawSpinningScreenWipe), before and after its tiles */
void BeginFISpinningWipe(const void *wipe, int elapsed, int screenMode);
void EndFISpinningWipe(void);
/* A ring of the Parabola Gun's ripple (RippleWeaponEffect_DrawShockwaveRipple), before and after its pieces */
void BeginFIRipple(const void *ring, int innerRadius, int outerRadius);
void EndFIRipple(void);
/* A band of the Forbidden Island storm's backdrop that scrolls, before its first packet and after its last */
void BeginFIStormBand(const void *scrollKeeper, const void *model, int scroll, int rightward, int textureMask,
                      const void *first);
void EndFIStormBand(const void *end);
/* DrawEffectPackets notes the effect queue before drawing it, each item with the packet area's next free
   place, and where it stops */
void BeginFIEffectPass(const void *queue, const void *end);
void AddFIEffectItem(const void *item, const void *packets);
void EndFIEffectPass(const void *packets);
/* An object that keeps what it queues in places of its own (the rising smoke's 14 puffs) says which place an
   item shows, and whether a new one starts there */
void FIEffectPlace(const void *item, int place, int starts);
/* The same for an item and the one `words` words after it, which takes the next place */
void FIEffectPlacePair(const void *item, int words, int place, int starts);
/* Items from `first` up to `end` that the game makes anew around its object each frame, so between frames they go
   along with the object */
void FIEffectsCarried(const void *first, const void *end);
/* Whether the game set a queued item's colors outright in this frame, so they don't go between frames */
void FIEffectColorsJumped(const void *item, int jumped);
/* The same for its size */
void FIEffectSizeJumped(const void *item, int jumped);
/* A beam made `flash` where it hits a wall in this frame, as it makes one there every frame */
void FINewestFlash(const void *beam, const void *flash);
/* What an object draws or queues for the effect pass in its turn is its own. The update loops note each turn
   and how it keeps its place at +0x10, in 16.16 (actors, objects, models, effects) or whole units (units, small
   entities). */
enum { TURN_WITHOUT_PLACE, TURN_PLACE_FIXED, TURN_PLACE_WHOLE };
void BeginFIObjectTurn(const void *object, int place);
void EndFIObjectTurn(void);
/* The object whose turn it is, or 0 between turns */
const void *FIObjectBeingUpdated(void);
#define FI_OBJECT_TURN(object, place, call) (BeginFIObjectTurn(object, place), call, EndFIObjectTurn())
/* Which piece of its drawing an object's next points belong to, and whether it is new in this frame, so points pair
   between frames. The numbers rise through the object's turn. */
void FIPointPiece(int piece, int starts);
/* The lock-on's 4 arrows (DrawLockOnReticle), written into the packet area from `packets` on; the point is
   scaled up by the map's scale */
void FILockOnArrows(const void *point, int innerRadius, int outerRadius, unsigned mode, unsigned color,
                    const void *packets);
/* The pickups' gems, the pulsing shapes of DrawPulsingShapes. The list is noted before it is drawn, then
   each shape, and where the drawing stops. */
void BeginFIPulsingShapes(const void *first, const void *end);
void AddFIPulsingShape(const void *shape, const void *packets);
void EndFIPulsingShapes(const void *packets);
/* The Shining Laser's beam (DrawShiningLaserBeamGeometry), before and after it */
void BeginFILaserBeam(const void *place, const void *turn, int level, int rings);
void EndFILaserBeam(void);
/* Hit sparks (DrawHitSparks), before the rays, at each ray, and after them */
void BeginFIHitSparks(const void *burst, unsigned brightness);
void AddFIHitSparkRay(const void *start, const void *end);
void EndFIHitSparks(void);
/* MegaMan's status trail (DrawPlayerStatusTrails), before its segments, at each older point, and after them */
void BeginFIStatusTrail(const void *owner, const void *newest, int index, int count, int width, unsigned mode,
                        int color_step);
void AddFIStatusTrailPoint(const void *place, int index);
void EndFIStatusTrail(void);
/* Sera's teleport flash (DrawRandomParticleQuads), drawn anew at random each frame. Noted before the rays, at
   each ray, and after them. */
void BeginFIRayBurst(const void *unit, unsigned brightness);
void AddFIRayBurstRay(unsigned start, unsigned end, unsigned color, int height);
void EndFIRayBurst(void);
/* A blast ring (UpdateBlastRing), before its bands, with each band's random step, and after them */
void BeginFIBlastRing(const void *unit, int radius, int height, unsigned color, int downward);
void AddFIBlastRingSegment(unsigned step);
void EndFIBlastRing(void);
/* Sera's black hole (DrawSeraBlackHole), before its pieces are worked out and after them */
void BeginFIBlackHole(const void *hole, int start, int height, int outward, unsigned frame_page);
void EndFIBlackHole(const void *end);
/* Sera's teleport light (SeraTeleportLight), before and after its strips */
void BeginFITeleportLight(const void *unit, int pitch, int length, const uint32_t *colors);
void EndFITeleportLight(void);
/* Sera's laser beam (SeraLaserBeam_DrawBeam), with the angles it turns the beam by, before and after its pieces */
void BeginFISeraLaserBeam(const void *beam, const void *turn, int size, int segments);
void EndFISeraLaserBeam(void);
/* Stage 52's column of rings (Stage52Unit_DrawRingColumn), with its rings' height and the lowest one's place,
   before and after its pieces */
void BeginFIRingColumn(const void *unit, int ringHeight, int firstHeight);
void EndFIRingColumn(void);
/* The spinning star flash (UpdateSpinningStarFlash), with the point it is drawn at, before and after its shapes */
void BeginFIStarFlash(const void *unit, const short *point);
void EndFIStarFlash(void);
/* A glow's tail (AttachedGlow_DrawTrail), noted once its pieces are written up to `end` */
void FIGlowTrail(const void *unit, const short *place, int width, int reach, const void *trail, int steps,
                 unsigned color, const void *end);
/* A ground shockwave (DrawGroundShockwave), before and after its bands */
void BeginFIGroundShockwave(const void *model, int x, int y, int z, int radius, int band_height, int time_left,
                            const void *texture);
void EndFIGroundShockwave(void);
#define BEGIN_FI_GROUND_SHOCKWAVE(model, radius, fade, texture)                                                        \
    BeginFIGroundShockwave(model, (model)->position.components.x.parts.units,                                          \
                           (model)->position.components.y.parts.units, (model)->position.components.z.parts.units,     \
                           radius, (model)->spawn.settings.spawnSetting3, fade, texture)
/* A segment of Galgalfummi's tongue (GalgalfummiTongue_DrawGeometry), before its ring is worked out and after
   it is drawn. `joined` is where the drawer puts the ring the segment joins, read at the end. */
void BeginFITongue(const void *segment, int x, int y, int z, const void *turn, int radius, int length, int first,
                   int last, const void *parent, const void *colors, const void *joined);
void EndFITongue(void);
/* A ribbon trail (GeetzWingtipTrail_TrackAndDraw, DrawOwnerTrail), once the distances its first piece starts from are
   set, with its points' ring of 26, the newest's place in it and the step its squares grow by, and after its pieces */
void BeginFIRibbonTrail(const void *trail, const short *x, const short *y, const short *z, int head, int count,
                        int newest_depth, int older_depth, int size_step);
void EndFIRibbonTrail(void);
/* The charge arcs (UpdateFingeriiChargeArcs), before its bolts, with each bolt's random seed as it starts, with
   its glow ball's radius, turn and color, and after the ball */
void BeginFIChargeArcs(const void *unit, int bolt_length, unsigned phase, unsigned glow);
void AddFIChargeArcBolt(unsigned seed);
void FIChargeArcsBall(int radius, const void *turn, unsigned color);
void EndFIChargeArcs(void);
/* The Blade Arm's beam (DrawZetsabreBeam), with its trail's 8 places and angles and the newest's place among
   them, and after its pieces */
void BeginFIBladeArmBeam(const void *beam, int length, int size, int head, const short *places,
                         const unsigned short *pitch, const unsigned short *yaw);
void EndFIBladeArmBeam(void);
/* The Shield Arm's shield (DrawShieldArmShield), before and after its pieces */
void BeginFIShield(const void *shield, int x, int y, int z, int radius, int frame);
void EndFIShield(void);
/* The Drill Arm's spin (DrawDrillArmSpin), before and after its rings */
void BeginFIDrillSpin(const void *spin, const int16_t *turn, const int16_t *hand, int brightness, uint32_t seed);
void EndFIDrillSpin(void);
/* The Crusher's blast rings (DrawCrusherBlastMesh), before and after them */
void BeginFICrusherRings(const void *blast, int x, int y, int z, const int16_t *turns, int radius, int time_left,
                         int counter);
void EndFICrusherRings(void);
/* The Aqua Blaster's spray (DrawAquaBlasterStreamTrail), before its streaks, at each streak, and after them */
void BeginFISpray(const void *spray);
void AddFISprayStreak(int drop, const int16_t *from, const int16_t *to, int life);
void EndFISpray(void);
/* The world map's tiles or place markers (Stage01_DrawBackgroundTiles, Stage01_DrawMarkers), and after them */
void BeginFIWorldMap(const void *owner, int scroll_x, int scroll_y);
void EndFIWorldMap(void);
/* A place in one of the game's lists of objects was given out (CreateActor, CreateEffect and the like), so what
   is drawn from there now is another object, even of the same type. */
void FIObjectCreated(const void *object);
/* The game put an object somewhere at once (a warp, a scene's mark), so it doesn't go there between frames. A
   camera that follows it cuts with it. */
void FIObjectPlaced(const void *object);
/* An object takes its place from the one that carries it, so it is put somewhere at once when its carrier is */
void FIObjectCarried(const void *object, const void *carrier);
/* An object stands at the floor's height, which FindFloorHeightAt gave as this. It is put somewhere at once when
   the floor under it appears or goes. */
void FIObjectOnFloor(const void *object, int height);
void FIOrbitCamera(const int *target, int distance, unsigned yaw, unsigned pitch, unsigned roll);
void FICameraShake(int shake);
void FISceneCamera(int shake);
/* What the game set its camera to (SetOrbitCamera, which its other cameras end in too). The orbit camera lowers
   its target by the shake (FICameraShake); a scene sets its shots directly (FISceneCamera), so a sudden change
   is a cut. */
void FISceneCameraExact(void);
/* A scene camera's glide as UpdateSceneCommandVectorTrack moves it a step, with its track (0 the focus, 1 the
   view), the value the game made of it and its easing. */
struct CameraGlide;
void FISceneCameraGlide(int track, const struct CameraGlide *glide, const int *value, int easing);
/* The game puts its camera somewhere at once, however near, so the frames don't go from the camera before to
   the next one it makes */
void FICameraCut(void);
/* Before each command of a scene camera's script; the command before it was a cut if it put the camera
   somewhere else */
void FISceneCameraCommand(void);
/* A walk-through exit moves MegaMan and everything the game keeps across it by this much, in whole units
   (GameplayStateActive) */
void FIAreaShift(int x, int z);
/* Widens the map's view at its sides by how far the camera turned and moved since the frame before
   (DrawMapGeometry), since the frames between game frames look partway back */
void WidenMapView(void);
/* The game updates its camera now (SnapshotAndUpdateCameraState). Objects drawn in their updates before it used
   the frame before's camera; the map, MegaMan and the effects' pass use the new one. */
void FICameraUpdate(void);
/* A shadow doesn't darken the one who casts it. AddShadow and AddShadowAt note who cast each queued shadow, and
   DrawShadows notes the packet it draws that shadow with. */
struct EntityBody;
void HookShadowCaster(const void *queued, const struct EntityBody *caster);
void HookShadowPacket(const void *packet, const void *queued);
/* Notes a shadow DrawShadows skips because the floor under its caster lies too far below, since it still lands on
   what lies between, and gives back the game's answer */
int HookShadowTooHigh(const void *queued, int too_high);
/* A shadow lands on whatever can be stood on, which is what queues a collision probe of the kinds
   ResolveCollisionContacts tests as platforms, 1 and 3 */
void HookPlatform(const void *entity, int kind);
#ifdef __cplusplus
}
#endif
