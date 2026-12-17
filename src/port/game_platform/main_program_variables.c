/* The main program's variables that no source file of the PS1 build defines. The PS1 build only gives their addresses,
   since nobody knows their order. The debug text's four bytes at 0x800790A0 are given the same way. Addresses are the
   US version's, in order. The startup code clears 0x80078C78-0x800A4047, so they all start at zero. */

#include "scalar_types.h"
#include "audio_initialize_data.h"
#include "audio_sequence_apply.h"
#include "audio_sequence_events.h"
#include "audio_sequence_timer.h"
#include "audio_state.h"
#include "auto_nav.h"
#include "background_layer_sources.h"
#include "background_layers.h"
#include "collision_links.h"
#include "collision_resolution.h"
#include "controller.h"
#include "debug_font.h"
#include "disc_restart_task.h"
#include "door_scenes.h"
#include "draw_buffer_setup.h"
#include "entity.h"
#include "entity_animation_functions.h"
#include "entity_lifetime_functions.h"
#include "entity_model_parts.h"
#include "event_scene.h"
#include "flutter_stages.h"
#include "formation_state.h"
#include "game_bin_flags.h"
#include "game_globals.h"
#include "hit_spheres.h"
#include "load_game_card_scan.h"
#include "main_commands.h"
#include "main_disc.h"
#include "main_disc_image_header.h"
#include "main_disc_music_jobs.h"
#include "main_disc_queue_dispatch.h"
#include "main_disc_queue_maintenance.h"
#include "main_disc_read_callback.h"
#include "main_disc_sector_blocks.h"
#include "main_disc_sector_ring.h"
#include "main_disc_sound_jobs.h"
#include "main_display_state.h"
#include "main_flow_functions.h"
#include "title_screen.h"
#include "main_functions.h"
#include "main_game_loop.h"
#include "main_hardware.h"
#include "main_memory_card.h"
#include "main_memory_card_io.h"
#include "main_resource_release.h"
#include "main_resource_slots.h"
#include "main_resource_state.h"
#include "main_resource_tables.h"
#include "main_state_words.h"
#include "main_tables.h"
#include "main_threads.h"
#include "main_video.h"
#include "main_vram_staging.h"
#include "map_render_state.h"
#include "map_streams.h"
#include "message_data.h"
#include "minimap_runtime_state.h"
#include "mission_banner.h"
#include "recorded_input.h"
#include "runtime_startup.h"
#include "save_state_views.h"
#include "scene_data.h"
#include "scene_event_control.h"
#include "scene_event_runners.h"
#include "scene_functions.h"
#include "scene_geometry_packets.h"
#include "screen_fade_state.h"
#include "screen_fades.h"
#include "spawner_runtime.h"
#include "stage_event_reset.h"
#include "stage_loading.h"
#include "stage_shared_values.h"
#include "sub_screen_menu_state.h"
#include "sub_screen_open.h"

/* 0x80078CB0 - 0x80078FD3, the small variables */

/* 0x80078CB0 */
BackgroundLayerSettings **g_backgroundLayerSources;

/* 0x80078CF0 */
GroupSpawn **g_stageSpawnGroups;

/* 0x80078CFD */
signed char g_selectedDebugTextPage;

/* 0x80078D00 */
AreaZoneBounds *g_areaZones;

/* 0x80078D40 */
WalkRoutePoint **g_stageWalkRoutes;

/* 0x80078D48 */
MainDiscMusicJob g_discMusicJobs[2];

/* 0x80078D68 */
uint32_t g_actorReleaseMask;

/* 0x80078D6C */
uint16_t g_pointDrawDistances[3];

/* 0x80078D74 - ClearDiscRequestQueue points it at g_discRequestQueue. */
MainDiscRequest *g_discRequestWrite;

/* 0x80078D78 */
EntityStats **g_entityStats;

/* 0x80078D7C */
uint8_t g_screenMode;

/* 0x80078D80 */
uint32_t g_objectLiveMask;

/* 0x80078D84 */
uint32_t g_memoryCardStatus;

/* 0x80078D88 */
uint32_t g_effectLiveMask;

/* 0x80078D8C */
int16_t *g_audioListenerRot;

/* 0x80078D90 - One bit for each 0x200-byte block of g_mainVramStagingBuffers that changed. */
uint32_t g_vramStagingDirtyRows;

/* 0x80078D94 */
SpawnTrigger **g_stageSpawnTriggers;

/* 0x80078D98 */
volatile uint32_t g_vsyncCounter;

/* 0x80078D9C */
uint8_t g_backgroundBlue;

/* 0x80078DA0 */
DiscAudioJobsReady g_discAudioJobsReady;

/* 0x80078DA4 */
CollisionProbe *g_collisionProbeWrite;

/* 0x80078DA8 */
StageEncounters *g_stageEncounters;

/* 0x80078DAC */
EntityBody **g_collisionBodyWrite;

/* 0x80078DB0 */
uint8_t g_backgroundGreen;

/* 0x80078DB1 */
uint8_t g_backgroundRed;

/* 0x80078DB2 */
uint16_t g_unusedRuntimeWord;

/* 0x80078DB4 */
union AudioListenerPosition *g_audioListenerPos;

/* 0x80078DB8 */
void (*g_mapTileColorAdjust)(void);

/* 0x80078DBC */
uint32_t g_objectReleaseMask;

/* 0x80078DC0 */
uint32_t g_effectReleaseMask;

/* 0x80078DC4 */
uint16_t g_drawDistances[3];

/* 0x80078DCA */
uint16_t g_discRequestFlags;

/* 0x80078DCC */
int16_t g_screenPositionX;

/* 0x80078DCE */
uint16_t g_screenPositionY;

/* 0x80078DD0 */
void (*g_stageEventScene30)(EventScene *scene);

/* 0x80078DD4 */
DiscFileTableSelection g_discFileTableSelection;

/* 0x80078DD8 */
uint32_t g_discVoicePlaybackFlags;

/* 0x80078DDC */
UnitFunc *g_unitTypes;

/* 0x80078DE0 */
EntityStats **g_entityVariantStats;

/* 0x80078DE4 */
struct MainDiscSegment *g_stageVoiceClipsHigh;

/* 0x80078DE8 */
struct MainDiscSegment *g_stageVoiceClips;

/* 0x80078DEC - InitializeGameRuntime points it at g_drawBuffers[0]. */
DrawBuffer *g_currentDrawBuffer;

/* 0x80078DF0 */
ModelFunc **g_modelTypes;

/* 0x80078DF4 - InitializeDebugText points it at g_debugTextBuffer. */
uint8_t *g_debugTextEnd;

/* 0x80078DF8 */
FormationState g_formationState;

/* 0x80078E0C */
uint32_t g_spawnerFlags;

/* 0x80078E20 */
uint32_t g_unitLiveMask[2];

/* 0x80078E28 */
uint16_t g_discReadStatus;

/* 0x80078E2C */
uint32_t g_backgroundFrameCount;

/* 0x80078E30 */
uint8_t g_displayTransitionCounter;

/* 0x80078E34 */
uint32_t g_discRingWriteIndex;

/* 0x80078E38 */
uint8_t *g_demoInput;

/* 0x80078E3C */
uint8_t *g_demoInputCursor;

/* 0x80078E40 - InitializeAudioState sets each _00 to 0xFFFF. */
LoadedMusic g_loadedMusic[4];

/* 0x80078E60 */
uint32_t g_playingStreamChannels;

/* 0x80078E68 */
int32_t g_modelLiveMasks[2];

/* 0x80078E70 */
Minimap g_minimapRuntimeState;

/* 0x80078E8C */
EventSceneStepFunc *g_stageEventScenes;

/* 0x80078E90 */
EventSceneStepFunc g_stageEventScene08;

/* 0x80078E94 */
uint32_t g_keepLoopingSounds;

/* 0x80078E98 */
signed char g_sequenceVoiceVolumes[16];

/* 0x80078EA8 */
uint32_t g_unitReleaseMask;

/* 0x80078EAC */
uint32_t g_unitReleaseMaskHigh;

/* 0x80078EB0 */
SmallEntityFunc *g_smallTypes;

/* 0x80078EB8 */
void (*g_minimapDrawer)();

/* 0x80078EBC */
SpawnerByKind g_spawnerByKind;

/* 0x80078EC0 */
DR_MODE g_screenFadeModePackets[2];

/* 0x80078ED8 */
TILE g_screenFadePackets[2];

/* 0x80078EF8 */
uint32_t g_modelReleaseMask;

/* 0x80078EFC */
uint32_t g_modelReleaseMaskHigh;

/* 0x80078F00 */
uint16_t g_frameHblanks;

/* 0x80078F04 */
uint32_t g_messageGlobalFlags;

/* 0x80078F08 - SaveScreenForDiscTask and RestoreScreenAfterDiscTask copy all 20 bytes as g_mainTaskModes. */
ScreenFadeState g_screenFadeState;

/* 0x80078F20 */
BackgroundGradientState g_backgroundGradientState;

/* 0x80078F28 */
int32_t g_backgroundDrift;

/* 0x80078F2C */
uint16_t g_frameHblanksCopy;

/* 0x80078F2E - InitializeGameRuntime sets it to 1. */
uint8_t g_drawClearBackground;

/* 0x80078F30 - The title screen's record, which the code reaches through g_titleState and the two words after it */
uint32_t g_titleStateWords[5];
_Static_assert(sizeof(g_titleStateWords) == sizeof(TitleScreen), "the title screen's record fills the block");

/* 0x80078F44 */
uint32_t g_usedModelPartGroups;

/* 0x80078F48 */
AutoNav g_autoNav;

/* 0x80078F5C */
uint8_t g_discSavedScreenMode;

/* 0x80078F60 */
AreaSignal *g_areaSignals;

/* 0x80078F68 */
MainDiscCopyState g_discDecompressionState;

/* 0x80078F88 */
uint32_t g_smallEntityLiveMask;

/* 0x80078F90 */
MainFlowState g_mainFlowState;

/* 0x80078FA0 */
uint8_t g_discRingSectorReady[MAIN_DISC_READY_SECTOR_COUNT];

/* 0x80078FB4 */
AreaDoor *g_areaDoors;

/* 0x80078FB8 */
ActorFunc **g_actorTypes;

/* 0x80078FC0 */
uint32_t g_smallEntityReleaseMask;

/* 0x80078FC4 */
void (*g_stageMapDrawer)();

/* 0x80078FCC - ClearDiscRequestQueue points it at g_discRequestQueue. */
MainDiscRequest *g_currentDiscRequest;

/* 0x80078FD0 */
uint32_t g_playingLoopingSounds;

/* 0x800790A0 - 0x8009F8C7, the large variables. The debug text's four bytes come first. */

/* 0x800790A0 */
signed char g_debugFontBlinking;

/* 0x800790A1 */
signed char g_debugFontColorIndex;

/* 0x800790A2 */
signed char g_debugFontFrameTimer;

/* 0x800790A3 */
signed char g_debugFontFrameColor;

/* 0x800790A8 */
uint32_t g_playerOrderingTables[2][0x200];

/* 0x8007A0A8 */
LoopingSound g_loopingSounds[8];

/* 0x8007A108 */
struct ChannelFade g_audioChannelFades[6];

/* 0x8007A150 - UpdateActors runs the first 24 and UpdateMenuActors the last 8 (g_menuActors). */
Actor g_actors[32];

/* 0x8007CED0 */
EventScene g_eventScene;

/* 0x8007CF90 */
AudioState g_audioState;

/* 0x8007CFE8 - The space up to g_cameraState holds 2. */
MainDiscSoundJob g_discSoundJobs[2];

/* 0x8007D020 */
Camera g_cameraState;

/* 0x8007D130 */
uint32_t g_orderingTableBuffers[2][0x1000];

/* 0x80085130 */
uint32_t g_lightPattern[64];

/* 0x80085230 */
SceneObject g_objects[32];

/* 0x80086DB0 - 16 Effects. UpdateEffects runs all 16. */
Effect g_effects[16];

/* 0x80087DB0 */
QueuedShadow g_queuedShadows[QUEUED_SHADOW_COUNT];

/* 0x800880B0 */
MainVramStagingBuffers g_mainVramStagingBuffers;

/* 0x8008C0B0 */
Player g_player;

/* 0x8008C5C0 */
uint8_t g_discSectorRing[MAIN_DISC_READY_SECTOR_COUNT * 2048];

/* 0x800965E8 - InitializeGameRuntime fills it from the PS1 library's table, one value every 64 steps of a turn. */
short g_cosTable64[64];

/* 0x80096668 */
DiscReadState g_discReadState;

/* 0x800966D0 */
BackgroundLayer g_backgroundLayers[BACKGROUND_LAYER_COUNT];

/* 0x800968E0 - InitializeGameRuntime fills it like g_cosTable64. */
int16_t g_sinTable64[64];

/* 0x80096960 - Nothing checks for a full queue; the original has room for 64. */
CollisionProbe g_collisionProbeQueue[64];

/* 0x80096C60 - Nothing checks for a full queue; the original has room for 64. */
EntityBody *g_collisionBodyQueue[64];

/* 0x80096D60 */
SceneCamera g_sceneCamera;

/* 0x80096E18 */
SoundVoice g_soundVoices[24];

/* 0x80096FF8 - Only 0x500 bytes lie before g_collisionWorkspace, room for the first two channels. */
SequenceEvent g_sequenceEvents[2][SEQUENCE_EVENTS_PER_CHANNEL];

/* 0x800974F8 */
uint8_t g_collisionWorkspace[0x600];

/* 0x80097B20 - InitAudioStream sets the tags of banks 1 to 4 to 0xFF. */
SoundBankRecord g_soundBanks[5];

/* 0x80097B48 - 64 Units, as the loops in entity_pool_control.c run. */
Unit g_units[64];

/* 0x80098548 - One bit per flag. The save data copies all 0x120 bytes as 9 blocks of 32. */
uint8_t g_gameFlags[0x120];

/* 0x80098668 - The space up to g_models. PrintDebugText stops adding text at 0x49C bytes. */
uint8_t g_debugTextBuffer[0x4B0];

/* 0x80098B18 */
Model g_models[64];

/* 0x8009BE18 */
StageEventEntityTable g_stageEventEntityTable;

/* 0x8009BEA0 */
MainMemoryCardState g_memoryCardState;

/* 0x8009BED0 */
ControllerState g_controller0;

/* 0x8009BF28 */
DrawBuffer g_drawBuffers[2];

/* 0x8009C048 */
ControllerState g_controller1;

/* 0x8009C0A0 */
ControllerState g_eventController;

/* 0x8009C0F8 - ClearCurrentTaskFields clears one byte past the task it is given, which for the last task is the first
   byte of g_pulsingShapes. */
CooperativeTask g_cooperativeTasks[4];

/* 0x8009C2F8 - 64 PulsingShapes, room for one from each of the 64 models. Nothing checks for a full queue. */
PulsingShape g_pulsingShapes[64];

/* 0x8009C7F8 */
GameplayRuntimeState g_gameplayMemory;

/* 0x8009C950 */
ModelPartGroup g_modelPartGroups[32];

/* 0x8009DF50 */
BannerSprites g_sceneSpriteRecord;

/* 0x8009E068 */
AudioCommand g_audioCommandQueue[MAIN_COMMAND_COUNT];

/* 0x8009E1E8 - InitializeAudioState numbers each channel. */
struct StreamCommandVoice g_streamChannels[4];

/* 0x8009E5C8 */
SmallEntity g_smallEntities[32];

/* 0x8009E9C8 */
MapScreenRuntimeState g_mapScreenRuntimeState;

/* 0x8009E9F8 - One for each kind in g_spawnerByKind. UpdateSpawners runs all 3. */
SpawnerPool g_spawners;

/* 0x8009EA58 */
MainDiscRequest g_discRequestQueue[16];

/* 0x8009EB58 */
SequenceHardwareVoices g_sequenceHardwareVoices;

/* 0x8009EB88 - One byte for each of the 16 sequence voices. */
uint32_t g_sequenceFreeVoiceWords[4];

/* 0x8009EE18 - AddHitSphere stops at 96. The animation workspace stack starts here (ResetAnimationWorkspaceStack) and
   grows down into the 0x280 bytes the original leaves free below. */
HitSphere g_hitSpheres[96];

/* 0x8009F598 - The load and save menus show 5 saves. */
SaveSlotSummary g_saveSlotSummaries[5];

/* 0x8009F5C0 */
MessageWindow g_messageBoxes[5];

/* 0x8019A800 and 0x80176800 in the file buffer */
MessageWindow g_mapBuffer1MessageBoxBackup[5], g_mapBuffer0MessageBoxBackup[5];

/* 0x8009F840 */
HighlightPalettes g_highlightPalettes;

/* 0x8009F880 */
SubScreenMenu g_subScreen;
