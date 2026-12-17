#ifndef MML2_STAGE_TABLES_H
#define MML2_STAGE_TABLES_H

#include "area_door.h"
#include "callbacks.h"
#include "entity_spawn.h"
#include "event_scene.h"
#include "scalar_types.h"
#include "state_tables.h"

/* The area updates of the stage being played, by story part and then by area. The stage update code that
   several stages share reads these names, so each of those stages defines its own table under one of them:
   UpdateYosyonkeB and UpdateYosyonkeCity read g_stageAreaEvents, UpdateSaulKadaRuinsA and UpdateMandaRuinsA read
   g_stageAreaUpdates. */
extern StageAreaUpdate *g_stageAreaEvents[];
extern StageAreaUpdate *g_yosyonkeDStageAreaEvents[];
extern StageAreaUpdate *g_yosyonkeCityStageAreaEvents[];
extern StageAreaUpdate *g_yosyonkeCStageAreaEvents[];
extern StageAreaUpdate *g_yosyonkeBStageAreaEvents[];
extern StageAreaUpdate *g_yosyonkeAStageAreaEvents[];
extern StageAreaUpdate *g_stage46StageAreaEvents[];
extern StageAreaUpdate *g_saulKadaDesertStageAreaEvents[];
extern StageAreaUpdate *g_pokteVillageStageAreaEvents[];
extern StageAreaUpdate *g_poktePlainsStageAreaEvents[];
extern StageAreaUpdate *g_mandaRuinsCStageAreaEvents[];
extern StageAreaUpdate *g_kimotomaFStageAreaEvents[];
extern StageAreaUpdate *g_kimotomaEStageAreaEvents[];
extern StageAreaUpdate *g_kimotomaDStageAreaEvents[];
extern StageAreaUpdate *g_kimotomaCStageAreaEvents[];
extern StageAreaUpdate *g_icefieldCStageAreaEvents[];
extern StageAreaUpdate *g_icefieldAStageAreaEvents[];
extern StageAreaUpdate *g_calincaTundraBStageAreaEvents[];
extern StageAreaUpdate *g_calincaTundraAStageAreaEvents[];
extern StageAreaUpdate *g_calbaniaPlainsCStageAreaEvents[];
extern StageAreaUpdate *g_abandonedMineStageAreaEvents[];
extern StageAreaUpdate *g_stageAreaUpdates[];
extern StageAreaUpdate *g_stage53StageAreaUpdates[];
extern StageAreaUpdate *g_saulKadaRuinsEStageAreaUpdates[];
extern StageAreaUpdate *g_saulKadaRuinsDStageAreaUpdates[];
extern StageAreaUpdate *g_saulKadaRuinsCStageAreaUpdates[];
extern StageAreaUpdate *g_saulKadaRuinsBStageAreaUpdates[];
extern StageAreaUpdate *g_saulKadaRuinsAStageAreaUpdates[];
extern StageAreaUpdate *g_mandaRuinsAStageAreaUpdates[];
extern StageAreaUpdate *g_kimotomaBStageAreaUpdates[];

/* The first byte of the row that ends a list (spawn lists, door lists, spawn triggers), as in `{ LIST_END }`. */
#define LIST_END 0xFF

/* An entity's update function. It gets the entity's struct (Actor, Model, Unit, ...). In the type tables,
   UpdateActors calls g_actorTypes[actor->type][actor->subtype](actor); scene objects, units and small entities have
   one function per type (g_objectTypes, g_unitTypes, g_smallTypes). An unused actor or model type 0 points at a
   subtype table full of zeros. */

/* A stage event scene. PlayStageEventScene calls g_stageEventScenes[g_areaTransition.eventSceneIndex](scene). */

/* Empty tables. Several stages define their own table under each of these names, for their setup to read. */
extern SceneObjectFunc g_emptyObjectTypes[];
extern SceneObjectFunc g_stage54EmptyObjectTypes[];
extern SceneObjectFunc g_stage49EmptyObjectTypes[];
extern SceneObjectFunc g_stage39EmptyObjectTypes[];
extern SmallEntityFunc g_emptySmallTypes[];
extern SmallEntityFunc g_stage54EmptySmallTypes[];
extern SmallEntityFunc g_stage49EmptySmallTypes[];
extern EventSceneStepFunc g_emptyEventScenes[];
extern EventSceneStepFunc g_stage5BEmptyEventScenes[];
extern EventSceneStepFunc g_stage59EmptyEventScenes[];
extern EventSceneStepFunc g_stage52EmptyEventScenes[];
extern EventSceneStepFunc g_stage49EmptyEventScenes[];
extern EventSceneStepFunc g_stage3AEmptyEventScenes[];
extern EventSceneStepFunc g_stage1CEmptyEventScenes[];
extern EventSceneStepFunc g_motherZoneFEmptyEventScenes[];

/* An enemy spawn trigger (8 bytes) is an area of the map in 512-unit cells. The stage's list for the current area is
   g_stageSpawnTriggers[area] (SelectSpawnTriggers); a spawner waits until the player is inside one (IsInTriggerArea)
   and sends out its group (WaitForSpawnTrigger). */
typedef struct SpawnTrigger {
    uint8_t end; /* LIST_END ends the list */
    uint8_t _01;
    signed char group;    /* the spawn group it sends out (g_stageSpawnGroups[group]) */
    uint8_t flags;        /* SPAWN_TRIGGER_REARM, SPAWN_TRIGGER_MIRROR */
    signed char x, z;     /* corner of the area, in cells */
    uint8_t width, depth; /* size of the area, in cells */
} SpawnTrigger;

/* Bits of SpawnTrigger.flags */
#define SPAWN_TRIGGER_REARM 0x01  /* the group comes back once the player enters this area (WatchSpawnedGroup) */
#define SPAWN_TRIGGER_MIRROR 0x80 /* the group's spawns marked SPAWN_TURNS_WHEN_MIRRORED face the other way */

/* One entity of an enemy spawn group (24 bytes); SpawnGroup creates them until LIST_END. Like EntitySpawn, plus a
   stage flag. */
typedef struct GroupSpawn {
    uint8_t flags;       /* the entity's flags (ENTITY_ACTIVE, ENTITY_VISIBLE, ...) */
    uint8_t engineFlags; /* added to the entity's engineFlags, such as SPAWN_TURNS_WHEN_MIRRORED */
    uint8_t pool;        /* SPAWN_ACTOR, SPAWN_MODEL, SPAWN_UNIT, SPAWN_SMALL */
    uint8_t spawnFlags;  /* added to the entity's spawnFlags */
    uint8_t type;
    uint8_t subtype;
    uint8_t variant;
    uint8_t statsRow;
    uint8_t settings[4]; /* copied to the entity's spawnSettings */
    int16_t x;           /* position in whole world units */
    int16_t y;
    int16_t z;
    uint16_t heading;
    /* The spawn is skipped while this stage flag is set (IsStageFlagSet); the entity is tied to it
       (TrackSpawnedEntity). */
    uint32_t stageFlag;
} GroupSpawn;

/* in GroupSpawn.engineFlags, the entity is turned by 180 degrees when its trigger has SPAWN_TRIGGER_MIRROR */
#define SPAWN_TURNS_WHEN_MIRRORED 0x80

/* in FormationSpot.heading, marks the last spot of a formation */
#define FORMATION_LAST 0x8000

typedef struct FormationRange {
    uint8_t first; /* first formation choice of the group */
    uint8_t count; /* number of choices */
} FormationRange;

struct EncounterEnemy;
struct Encounter;
struct Formation;

/* A stage's random encounters (g_stageEncounters points at one). */
typedef struct StageEncounters {
    struct EncounterEnemy *enemies;
    struct Encounter *encounters;
    uint8_t *picks;                  /* 32 encounter numbers */
    struct Formation *formations;    /* four per choice */
    FormationRange *formationRanges; /* by formation group */
} StageEncounters;

/* Texture coordinates of a map tile texture (the top edge of a 32 x 32 tile in its texture page). The map drawing
   code takes the TileUv at (tile & 0x1F) in the table LoadMapRenderHeader was given and adds 0x1F to v for the
   bottom edge. */
typedef struct TileUv {
    uint8_t u0, v0; /* top left */
    uint8_t u1, v1; /* top right */
} TileUv;

/* A stage's map tile textures (LoadMapRenderHeader's first argument), by the tile number in a map cell (& 0x1F).
   First comes the texture of each tile, then the textures of its four quadrants. A tile close to the camera is split
   into quadrants, each drawn with a whole 32 x 32 texture of its own (one byte per quadrant, with bits 0-2 the
   texture's column in the page, bits 3-5 its row and bits 6-7 how it is turned). */
typedef struct MapTileTextures {
    TileUv tiles[32];
    uint8_t quadrantTextures[32][4];
} MapTileTextures;

/* One key of a palette fade (4 bytes). A palette fade unit fades a palette row from key to key (PaletteFade_BlendKeys);
   the first key also gives the destination row and, in flags bits 1-2, the size (0 = 1 row, 2 = 8 rows, 4 = 16 rows;
   a row is 16 colors). */
typedef struct PaletteFadeKey {
    uint8_t row;    /* palette row, in the VRAM staging rows or, with PALETTE_FADE_OWN_ROWS, in the fade's own rows */
    uint8_t flags;  /* PALETTE_FADE_OWN_ROWS; size bits in the first key */
    uint8_t frames; /* frames to reach this key */
    uint8_t next;   /* PALETTE_FADE_STOP, PALETTE_FADE_JUMP | key, or 0 for the next key */
} PaletteFadeKey;

#define PALETTE_FADE_OWN_ROWS 0x01 /* in PaletteFadeKey.flags, the row is one of StagePaletteFade.rows */

#define PALETTE_FADE_STOP 0xFF /* in PaletteFadeKey.next, the fade ends here */

#define PALETTE_FADE_JUMP 0x80 /* in PaletteFadeKey.next, continue at key (next & 0x7F) */

typedef struct Encounter {
    signed char *members; /* rows of the enemy list, one per formation spot; -1 ends */
    /* Bits 0-1 say how the formation is turned (0 by the spawner's heading, 1 by the player's), and bit 0 also
       means no pauses between spawns. Bits 2-3 are the tracking kind, and bits 4 and up the formation group
       (PickFormation). */
    uint16_t flags;
    int16_t distance;      /* how far ahead the formation's center is placed */
    int16_t leaveDistance; /* members farther than this from the player count as left behind */
    uint16_t leaveFrames;  /* frames a left-behind member is kept */
} Encounter;

#endif
