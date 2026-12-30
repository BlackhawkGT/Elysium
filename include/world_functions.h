#ifndef MML2_WORLD_FUNCTIONS_H
#define MML2_WORLD_FUNCTIONS_H

#include "scalar_types.h"
#include "state_tables.h"

struct Player;
struct EntityBody;
struct EntityHeader;
struct EntityMatrix;
struct EntityPosition;
struct Gauge;
struct MapPiece;
struct MapPieceDef;
struct ShortVector;
struct CornerPushPoint;
struct Spawner;
struct MapSpriteEntry;

extern void (*g_mapPieceBreakEffects[])(struct MapPiece *piece, struct MapPieceDef *definition);
/* What a hit does to a map piece, by the piece's state count (one to three). */
extern void (*g_mapPieceDamageHandlers[3])(struct MapPiece *, struct MapPieceDef *, uint32_t *);

uint32_t *AddMapSpriteList(uint32_t *packet, struct MapSpriteEntry *sprites);
uint32_t CanPlayerOpenDoor(struct Player *player, int arg);
void ClearMapPieceHits(void);
uint32_t *DrawAutoNavMarker(uint32_t *packet, int x, int y, int alternate);
uint32_t *DrawMapIcon(uint32_t *packet, short centerX, short centerY, uint32_t icon);
uint32_t *DrawMapPlayerArrow(uint32_t *packet, int x, int y);
uint32_t *DrawGaugeFrame(struct Gauge *gauge, uint32_t *packet, int screenY);
uint8_t GetMandaRuinsMapTile(uint8_t tile, int room);
void GetMapPiecePointPosition(struct MapPiece *piece, struct MapPieceDef *definition, short *position, int *width,
                              int *height);
int IsInTriggerArea(const void *query, const void *record, int mode);
unsigned int IsVerticalMoveUnblocked(struct ShortVector *step);
unsigned int IsVerticalMoveUnblockedWithMargin(struct ShortVector *step);
unsigned int IsXMoveFree(short *step);
unsigned int IsXStepWithinLimitAndFree(short *step);
int IsZMoveFree(struct ShortVector *step);
unsigned int IsZStepWithinLimitAndFree(short *step);
int MeasureWallAhead(struct Player *entity);
uint32_t PushOutAgainstMoveDirection(short *position, short *previousPosition, uint32_t pushOptions);
uint32_t PushOutAlongFace(short *position, uint32_t face);
int PushOutAtCornerWithHeight(struct ShortVector *position, int corner);
int PushOutByNearestFace(short *position, short *previousPosition, uint32_t pushOptions);
int PushOutToCorner(struct CornerPushPoint *position, int dir);
void SetCollisionSideFlagsX(short *push);
void SetCollisionSideFlagsY(struct ShortVector *push);
void SetCollisionSideFlagsZ(struct ShortVector *push);
void SetMapCellAttributes(int cellX, int cellZ, uint32_t texture, uint32_t upperBits);
void SetMapPieceFlag(uint16_t piece, int on);
void ShowMissionBanner(unsigned short screenX, unsigned short screenY, int banner);
void ShowPurpleTopLifeGauge(struct EntityBody *owner, char style, uint8_t shift);
void ShowTopLifeGauge(struct EntityBody *owner, char type, uint8_t shift, uint32_t color);
void SlideGauge(struct Gauge *gauge);
void SpawnFormation(struct Spawner *spawner);
int StartSpawnerGroup(struct Spawner *spawner, int group);
void StartTalkCameraBlend(int closedEarly);
uint8_t *TrackSpawnedEntity(int trackType, struct EntityHeader *entity, int stageFlag);
void MoveRiderWithPlatform(struct EntityBody *rider, struct EntityBody *platform);
void TransformCollisionVector(struct EntityMatrix *matrix, struct EntityPosition *point, struct EntityPosition *center);
int UpdateEncounterEnemies(struct Spawner *spawner);
void UpdateGauge1(struct Gauge *gauge);
void WaitForSpawnTrigger(struct Spawner *record);
void WatchSpawnedGroup(struct Spawner *record);

#endif
