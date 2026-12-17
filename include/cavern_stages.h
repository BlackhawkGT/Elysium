#ifndef MML2_CAVERN_STAGES_H
#define MML2_CAVERN_STAGES_H

#include "area_signal.h"
#include "entity_pool_updates.h"
#include "entity_spawn.h"
#include "state_tables.h"
#include "stage_palette_fades.h"
#include "stage_tables.h"
#include "callbacks.h"

#define FLAG_KIMOTOMA_CAVERNS_TREASURE_TAKEN 0xb7
#define FLAG_KITO_CAVERNS_TREASURE_TAKEN 0xba

extern StageAreaUpdate g_kitoCavernsAreaUpdates[];
extern StageAreaUpdate g_kimotomaCavernsAreaUpdates[];
extern EntitySpawn g_kitoCavernsArea12FloatingTreasure[1];
extern EntitySpawn g_kimotomaCavernsArea10FloatingTreasure[1];

extern ActorFunc *g_guildRuinsActorTypes[];
extern ModelFunc *g_guildRuinsModelTypes[];
extern SceneObjectFunc g_guildRuinsObjectTypes[35];
extern UnitFunc g_guildRuinsUnitTypes[16];
extern SmallEntityFunc g_guildRuinsSmallTypes[32];
extern SpawnTrigger *g_guildRuinsLayout1SpawnTriggers[];
extern GroupSpawn *g_guildRuinsLayout1SpawnGroups[];
extern SpawnTrigger *g_guildRuinsLayout2SpawnTriggers[];
extern GroupSpawn *g_guildRuinsLayout2SpawnGroups[];
extern SpawnTrigger *g_guildRuinsSpawnTriggers[];
extern GroupSpawn *g_guildRuinsSpawnGroups[];
extern EventSceneStepFunc g_guildRuinsEventScenes[];

extern ActorFunc *g_kitoCavernsActorTypes[];
extern ModelFunc *g_kitoCavernsModelTypes[];
extern SceneObjectFunc g_kitoCavernsObjectTypes[16];
extern UnitFunc g_kitoCavernsUnitTypes[16];
extern SmallEntityFunc g_kitoCavernsSmallTypes[16];
extern SpawnTrigger *g_kitoCavernsSpawnTriggers[];
extern GroupSpawn *g_kitoCavernsLayout3SpawnGroups[];
extern GroupSpawn *g_kitoCavernsLayout2SpawnGroups[];
extern GroupSpawn *g_kitoCavernsSpawnGroups[];
extern StagePaletteFade g_kitoCavernsPaletteFades[];
extern EventSceneStepFunc g_kitoCavernsEventScenes[];

extern ActorFunc *g_kimotomaCavernsActorTypes[];
extern ModelFunc *g_kimotomaCavernsModelTypes[];
extern SceneObjectFunc g_kimotomaCavernsObjectTypes[36];
extern UnitFunc g_kimotomaCavernsUnitTypes[];
extern SmallEntityFunc g_kimotomaCavernsSmallTypes[33];
extern SpawnTrigger *g_kimotomaCavernsSpawnTriggers[];
extern GroupSpawn *g_kimotomaCavernsLayout3SpawnGroups[];
extern GroupSpawn *g_kimotomaCavernsLayout2SpawnGroups[];
extern GroupSpawn *g_kimotomaCavernsSpawnGroups[];
extern StagePaletteFade g_kimotomaCavernsPaletteFades[];
extern EventSceneStepFunc g_kimotomaCavernsEventScenes[];

extern AreaSignal g_guildRuinsAreaSignals[4];
extern AreaSignal g_kimotomaCavernsAreaSignals[3];

void DrawMapKitoCaverns(void);

#endif
