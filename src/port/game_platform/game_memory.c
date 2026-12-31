/* The places the game's code reaches by the PS1's memory layout, on 16-byte starts for their 4- and 8-byte numbers */
#include <stddef.h>
#include <string.h>

#include "area_signal.h"
#include "collision_state.h"
#include "entity.h"
#include "entity_lifetime_functions.h"
#include "entity_model_parts.h"
#include "event_scene.h"
#include "game_globals.h"
#include "gameplay_state.h"
#include "gauges.h"
#include "hit_spheres.h"
#include "main_disc.h"
#include "map_render_settings.h"
#include "menu_data.h"
#include "message_dialogue_position.h"
#include "sub_screen_page_data.h"
#include "game_platform/objects.h"
#include "blitzkrieg.h"
#include "engurbot_glyde_car.h"
#include "bal_kacche_trigger.h"
#include "galgalfummi.h"
#include "galgalfummi_tongue.h"
#include "gemeinschaft_janfoden.h"
#include "model_part_group.h"
#include "rimblemenji.h"
#include "sera_sweeping_beam.h"
#include "wave_fight_controller.h"

_Static_assert(sizeof(GalgalfummiData) <= sizeof(g_actors[0].data), "GalgalfummiData must fit in an actor's data");
/* Structs that reach past their entity's data area, into the room the entity keeps for them in 64-bit */
_Static_assert(sizeof(GalgalfummiTongueModel) <= sizeof(Model), "Galgalfummi's tongue head must fit in a model");
_Static_assert(sizeof(SeraSweepingBeamObject) <= sizeof(SceneObject), "Sera's sweeping beam must fit in an object");
_Static_assert(sizeof(WaveFightController) <= sizeof(SmallEntity), "the wave fight's controller must fit in an entity");
_Static_assert(sizeof(BalKaccheTriggerEntity) <= sizeof(SmallEntity), "Bal Kacche's trigger must fit in an entity");
/* Structs the bosses keep in a model part group, at the places their code puts them */
_Static_assert(0x20 + sizeof(BlitzkriegData) <= offsetof(ModelPartGroup, positions), "BlitzkriegData must end before "
                                                                                      "the part positions");
_Static_assert(0x40 + sizeof(GalgalfummiMove) <= offsetof(ModelPartGroup, positions), "GalgalfummiMove must end "
                                                                                       "before the part positions");
_Static_assert(0x40 + sizeof(RimblemenjiExtra) <= offsetof(ModelPartGroup, positions), "RimblemenjiExtra must end "
                                                                                        "before the part positions");
_Static_assert(sizeof(GemeinschaftParts) <= sizeof(ModelPartGroup), "GemeinschaftParts must fit in a part group");
_Static_assert(sizeof(GemeinschaftGlydeCarParts) <= sizeof(ModelPartGroup),
               "GemeinschaftGlydeCarParts must fit in a part group");
_Static_assert(sizeof(GemeinschaftGlydeCarParts) - offsetof(GemeinschaftGlydeCarParts, hits) == 0x80,
               "the car's hit records and what follows them take the last 0x80 bytes of its part group in 32-bit");

_Alignas(16) uint8_t g_fastMemory[FAST_MEMORY_SIZE];
void *g_fastMemoryPointers[FAST_MEMORY_SIZE / 4];
_Alignas(16) uint8_t g_fileMemory[FILE_MEMORY_SIZE];

/* On the PS1 a hit sphere keeps its hit record in 19 bits, the record's word in the PS1's 2 MB of memory. Here they
   hold the sphere's number, and the record waits in that sphere's place below, one for each sphere AddHitSphere takes
   (US 0x80042700). */
#define HIT_SPHERES 96

static const void *s_hitRecords[HIT_SPHERES];

uint32_t HitRecordNumber(const void *hit)
{
    s_hitRecords[g_hitSphereCount] = hit;
    return g_hitSphereCount;
}

void *HitRecordAt(uint32_t number)
{
    return number < HIT_SPHERES ? (void *)s_hitRecords[number] : 0;
}

uint32_t *const g_modelReleaseMasks[2] = {&g_modelReleaseMask, &g_modelReleaseMaskHigh};
uint32_t *const g_unitReleaseMasks[2] = {&g_unitReleaseMask, &g_unitReleaseMaskHigh};

/* A byte number of 0x1FFFFFFF (index -1) takes the PS1's address to its uncached view of the byte before the flags
   (US 0x80098547), the last byte of g_units. */
uint8_t *GameFlagByteToTest(uint32_t byteNumber)
{
    return byteNumber == 0x1FFFFFFF ? &g_units[63].data.bytes[15] : g_gameFlags + byteNumber;
}

extern uint8_t g_icefieldACellZones[], g_calbaniaPlainsBCellZones[], g_saulKadaRuinsCCellZones[], g_glydesBaseACellZones[],
    g_elysiumCellZones[];
extern MainDiscSegment g_icefieldBVoiceClipsHigh[], g_icefieldCVoiceClipsHigh[], g_mandaRuinsAVoiceClipsHigh[],
    g_mandaRuinsBVoiceClipsHigh[], g_mandaRuinsCVoiceClipsHigh[], g_defensePlatformAVoiceClipsHigh[],
    g_defensePlatformBVoiceClipsHigh[], g_ninoShipDockVoiceClipsHigh[], g_saulKadaRuinsVoiceClipsHigh[],
    g_saulKadaRuinsEVoiceClipsHigh[], g_calincaRuinsCVoiceClipsHigh[], g_glydesBaseBVoiceClipsHigh[],
    g_ninoRuinsAVoiceClipsHigh[];
extern MapRenderSettings g_calincaRuinsAAreaDrawSettings[], g_calincaRuinsBAreaDrawSettings[],
    g_tutorialAreaDrawSettings[], g_guildRuinsAreaDrawSettings[], g_pokteCavernsAAreaDrawSettings[],
    g_stage55AreaDrawSettings[];

/* Calinca Tundra A and B keep the PS1 address of their encounter formation ranges there */
static const uint32_t s_tundraAFormationRanges = 0x800F01FC, s_tundraBFormationRanges = 0x800FCADC;

/* An entity with no signal listed reads index -1, in front of its stage's table. Its 2 halfwords are the last 4 bytes
   of what the stage file keeps there. A stage left out has 0, a palette fade with no rows. */
static const struct {
    uint8_t stage;
    const void *bytes;
} s_beforeSignalTables[] = {
    {0x0D, &s_tundraAFormationRanges},
    {0x0E, &s_tundraBFormationRanges},
    {0x10, g_icefieldACellZones + 28},
    {0x11, &g_icefieldBVoiceClipsHigh[17].stream},
    {0x12, &g_mandaRuinsAVoiceClipsHigh[31].stream},
    {0x13, &g_mandaRuinsBVoiceClipsHigh[31].stream},
    {0x14, &g_mandaRuinsCVoiceClipsHigh[31].stream},
    {0x15, &g_defensePlatformAVoiceClipsHigh[48].stream},
    {0x16, &g_defensePlatformBVoiceClipsHigh[48].stream},
    {0x17, &g_ninoShipDockVoiceClipsHigh[48].stream},
    {0x1D, &g_icefieldCVoiceClipsHigh[17].stream},
    {0x22, g_calbaniaPlainsBCellZones + 28},
    {0x26, &g_saulKadaRuinsVoiceClipsHigh[58].stream},
    {0x27, &g_saulKadaRuinsVoiceClipsHigh[58].stream},
    {0x28, g_saulKadaRuinsCCellZones + 28},
    {0x2D, &g_calincaRuinsAAreaDrawSettings[9].mediumDetail},
    {0x2E, &g_calincaRuinsBAreaDrawSettings[11].mediumDetail},
    {0x2F, &g_calincaRuinsCVoiceClipsHigh[60].stream},
    {0x30, g_glydesBaseACellZones + 28},
    {0x31, &g_glydesBaseBVoiceClipsHigh[22].stream},
    {0x34, &g_saulKadaRuinsEVoiceClipsHigh[58].stream},
    {0x35, &g_ninoRuinsAVoiceClipsHigh[48].stream},
    {0x40, g_elysiumCellZones + 28},
    {0x4A, &g_tutorialAreaDrawSettings[6].mediumDetail},
    {0x4D, &g_guildRuinsAreaDrawSettings[8].mediumDetail},
    {0x4E, &g_pokteCavernsAAreaDrawSettings[9].mediumDetail},
    {0x55, &g_stage55AreaDrawSettings[6].mediumDetail},
};

AreaSignal *AreaSignalToRead(AreaSignal *table, int index)
{
    static AreaSignal before;
    uint16_t halves[2] = {0, 0};
    size_t i;
    if (index != -1) {
        return table + index;
    }
    for (i = 0; i < sizeof(s_beforeSignalTables) / sizeof(s_beforeSignalTables[0]); ++i) {
        if (s_beforeSignalTables[i].stage == g_gameplayState.location.bytes.stage) {
            memcpy(halves, s_beforeSignalTables[i].bytes, sizeof(halves));
        }
    }
    before.lastFrame = halves[0];
    before.thisFrame = halves[1];
    return &before;
}

/* Three Nino Ruins stages pass PlaySoundAt no position. On the PS1 the register still holds what IsGameFlagSet left,
   the address of the flag's byte, so the sound takes its place from the flag bytes. */
const struct EntityPosition *GameFlagBytesAsPosition(unsigned flag)
{
    return (const struct EntityPosition *)(g_gameFlags + (flag >> 3));
}

extern MapPageFileRange g_mapPageFileRanges[];

/* A stage without a map has file -1, which reads in front of the table. On the PS1 that is the map page's last menu
   node, whose size is 0, so nothing loads. */
MapPageFileRange *MapPageFileRangeOf(int file)
{
    static MapPageFileRange none;
    return file < 0 ? &none : &g_mapPageFileRanges[file];
}

/* A stage with no name has -1 in g_stageLocationNameIds. On the PS1 that reads the halfword in front of
   g_locationNames, 0 on both discs (US 0x8007032A, JP 0x8007073A), so the text starts at the table's first bytes. */
uint16_t MessageTextOffset(const uint8_t *table, int index)
{
    return index == -1 && table == (const uint8_t *)g_locationNames ? 0 : ((const uint16_t *)table)[index];
}

extern uint32_t g_mapPieceHitQueue[64];
extern uint16_t g_mapPieceHitCount;
extern uint16_t g_mapPieceDamage[64];
extern uint16_t g_mapPieceGroupDamage[64];

/* Clears the gauges along with the HUD and the map damage like it does on the PS1 (US 0x800E0BD8) */
void ClearGauges(void)
{
    memset(g_gauges, 0, sizeof(g_gauges));
    memset(&g_hudState, 0, sizeof(g_hudState));
    memset(&g_dialogueTargetPoint, 0, sizeof(g_dialogueTargetPoint));
    memset(g_mapPieceHitQueue, 0, sizeof(g_mapPieceHitQueue));
    g_mapPieceHitCount = 0;
    memset(g_mapPieceDamage, 0, sizeof(g_mapPieceDamage));
    memset(g_mapPieceGroupDamage, 0, 36 * sizeof(g_mapPieceGroupDamage[0])); /* the PS1 stops here too */
}

/* Clears the last race before it starts a new one like it does on the PS1 (US 0x800E72C0).
   Causes corruption without it. */
void ClearLastRace(void)
{
    memset(&g_stageSharedValues, 0, sizeof(g_stageSharedValues));
    memset(&g_modelPartGroups[0], 0, sizeof(g_modelPartGroups[0]));
    memset(&g_modelPartGroups[1], 0, sizeof(uint32_t));
}

/* Damage to map pieces after the first 64 lands on the PS1 in the group damages and then the auto-nav search's tables
   (US 0x800E0E30), which are cleared or filled again before they are read. */
uint16_t *MapPieceDamageAt(unsigned piece)
{
    static uint16_t unread;
    return piece < 64 ? &g_mapPieceDamage[piece] : piece < 128 ? &g_mapPieceGroupDamage[piece - 64] : &unread;
}

static void *data_area_end(uint8_t *last, size_t at, size_t data, size_t originalArea, size_t area)
{
    return at == data + originalArea - 4 ? last + (area - originalArea) : last;
}

/* The game clears an entity's data area up to its last word as the PS1 lays it out (data.words[7] and the like), which
   in 64-bit is the last word of a larger area. */
void *DataAreaEnd(void *last)
{
    const uintptr_t place = (uintptr_t)last, scene = (uintptr_t)&g_eventScene;
    int i;
    for (i = 0; i < OBJECT_LISTS; ++i) {
        const ObjectListLayout *list = &g_objectLists[i];
        const uintptr_t first = (uintptr_t)list->first;
        if (place >= first && place < first + list->count * list->size) {
            return data_area_end(last, (place - first) % list->size, list->data, list->originalDataSize,
                                 list->dataSize);
        }
    }
    if (place >= scene && place < scene + sizeof(g_eventScene)) {
        return data_area_end(last, place - scene, offsetof(EventScene, actorTimeData.data), 16,
                             sizeof(g_eventScene.actorTimeData.data));
    }
    return last;
}
