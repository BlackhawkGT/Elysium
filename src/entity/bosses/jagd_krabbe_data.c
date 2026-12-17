#include "jagd_krabbe.h"
#include "jagd_krabbe_scene_states.h"
#include "state_tables.h"
#include "tron_story.h"
#include "jagd_krabbe_tables.h"
#include "collision_shape.h"

void JagdKrabbe_ChooseAttack(Actor *self);
void JagdKrabbe_WaitAndSetDefeatedFlag(Actor *self);
void JagdKrabbe_SpinInPlaceAndFire(Actor *self);
void JagdKrabbe_SlamClaws(Actor *self);
void JagdKrabbe_FireShotsAtPlayer(Actor *self);
void JagdKrabbe_TurnAwayAndFireShots(Actor *self);
void JagdKrabbe_JumpAtPlayer(Actor *self);
void JagdKrabbe_LobShots(Actor *self);
void JagdKrabbe_RecoverFromHit(Actor *self);
void JagdKrabbe_SpinAndSlideAtPlayer(Actor *self);
void JagdKrabbe_PokteArrival_Init(Actor *self, JagdKrabbeData *data, EventScene *scene);
void JagdKrabbe_RunAction(Actor *self, JagdKrabbeData *track, EventScene *scene);

/* 0x800FA1A0 in DAT/ST2502T.BIN */
ActorFunc g_jagdKrabbeBattleSteps[] = {
    JagdKrabbe_ChooseAttack,       JagdKrabbe_WaitAndSetDefeatedFlag,
    JagdKrabbe_SpinInPlaceAndFire, JagdKrabbe_SlamClaws,
    JagdKrabbe_FireShotsAtPlayer,  JagdKrabbe_TurnAwayAndFireShots,
    JagdKrabbe_JumpAtPlayer,       JagdKrabbe_LobShots,
    JagdKrabbe_RecoverFromHit,     JagdKrabbe_SpinAndSlideAtPlayer,
};

/* 0x800FA1F0 */
JagdKrabbeMessageLine g_jagdKrabbeLine3 = { 0x96 };

/* 0x800FA1F4 */
CollisionShape g_jagdKrabbePokteCollisionShape = { -768, 768, -512, 0, -640, 640 };

/* 0x800FA200 in DAT/ST2502T.BIN */
JagdKrabbeSceneAction g_jagdKrabbeVariant1States[] = {
    JagdKrabbe_PokteArrival_Init,
    JagdKrabbe_RunAction,
};

void Bluecher_GrampsShipScene_Variant0(Actor *self, EventScene *scene);
void Bluecher_GrampsShipScene_Variant1(Actor *self, EventScene *scene);
void Bluecher_GrampsShipScene_Variant2(Actor *self, EventScene *scene);
void Bluecher_GrampsShipScene_Variant3(Actor *self, EventScene *scene);
void JagdKrabbe_PokteArrival_DropAndLandOnCue2(Actor *self, JagdKrabbeData *data, EventScene *scene);
void JagdKrabbe_PokteArrival_PlayAnimation31OnCue3(Actor *self, JagdKrabbeData *data, EventScene *scene);
void JagdKrabbe_SettleOnFloor(Actor *self, JagdKrabbeData *data, EventScene *scene);
void JagdKrabbe_SettleOnFloor2(Actor *self, JagdKrabbeData *data, EventScene *scene);

/* 0x800F5330 */
ActorSceneFunc g_bluecherGrampsShipSceneVariants[] = {
    Bluecher_GrampsShipScene_Variant0,
    Bluecher_GrampsShipScene_Variant1,
    Bluecher_GrampsShipScene_Variant2,
    Bluecher_GrampsShipScene_Variant3,
};

/* 0x800FA208 in DAT/ST2502T.BIN */
JagdKrabbeSceneAction g_jagdKrabbeActions[] = {
    0,
    0,
    JagdKrabbe_PokteArrival_DropAndLandOnCue2,
    JagdKrabbe_PokteArrival_PlayAnimation31OnCue3,
    0,
    0,
    0,
    JagdKrabbe_SettleOnFloor,
    0,
    0,
    JagdKrabbe_SettleOnFloor2,
    JagdKrabbe_SettleOnFloor2,
    JagdKrabbe_SettleOnFloor2,
    0,
    0,
};

/* 0x800FA244 */
CollisionShape g_jagdKrabbeVariant2CollisionShape = { -768, 768, -512, 0, -640, 640 };

/* The tables a load of their file puts back */
const FileTable g_fileTables_entity_bosses_jagd_krabbe_data[] = {
    {"DAT/ST2502T.BIN", (void *)&g_jagdKrabbeActions, sizeof(g_jagdKrabbeActions)},
    {"DAT/ST2502T.BIN", (void *)&g_jagdKrabbeBattleSteps, sizeof(g_jagdKrabbeBattleSteps)},
    {"DAT/ST2502T.BIN", (void *)&g_jagdKrabbeLine3, sizeof(g_jagdKrabbeLine3)},
    {"DAT/ST2502T.BIN", (void *)&g_jagdKrabbePokteCollisionShape, sizeof(g_jagdKrabbePokteCollisionShape)},
    {"DAT/ST2502T.BIN", (void *)&g_jagdKrabbeVariant1States, sizeof(g_jagdKrabbeVariant1States)},
    {"DAT/ST2502T.BIN", (void *)&g_jagdKrabbeVariant2CollisionShape, sizeof(g_jagdKrabbeVariant2CollisionShape)},
    {"DAT/ST25T.BIN", (void *)&g_jagdKrabbeActions, sizeof(g_jagdKrabbeActions)},
    {"DAT/ST25T.BIN", (void *)&g_jagdKrabbeBattleSteps, sizeof(g_jagdKrabbeBattleSteps)},
    {"DAT/ST25T.BIN", (void *)&g_jagdKrabbeLine3, sizeof(g_jagdKrabbeLine3)},
    {"DAT/ST25T.BIN", (void *)&g_jagdKrabbePokteCollisionShape, sizeof(g_jagdKrabbePokteCollisionShape)},
    {"DAT/ST25T.BIN", (void *)&g_jagdKrabbeVariant1States, sizeof(g_jagdKrabbeVariant1States)},
    {"DAT/ST25T.BIN", (void *)&g_jagdKrabbeVariant2CollisionShape, sizeof(g_jagdKrabbeVariant2CollisionShape)},
    {"DAT/ST3AT.BIN", (void *)&g_bluecherGrampsShipSceneVariants, sizeof(g_bluecherGrampsShipSceneVariants)},
    {0},
};
