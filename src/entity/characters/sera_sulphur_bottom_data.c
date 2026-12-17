#include "entity_helpers.h"
#include "handler_tables.h"
#include "sera_sulphur_scene.h"
#include "state_tables.h"
#include "collision_shape.h"

void Sera_SulphurBottom_Init(Actor *self, EventScene *scene);

/* 0x800F9780 */
Handler g_seraSulphurBottomStates[] = {
    Sera_SulphurBottom_Init,
    Sera_SulphurBottom_RunVariant,
    RemoveActorState,
};

void Sera_AfterGeetzBattle_TalkThenWalkAway(Actor *self, EventScene *scene);

/* 0x800F2110 */
ActorSceneFunc g_seraAfterGeetzBattleVariants[] = {
    Sera_AfterGeetzBattle_TalkThenWalkAway,
};

/* 0x800F2114 */
CollisionShape g_seraAfterGeetzBattleCollisionShape = { -32, 32, -160, 0, -32, 32 };

/* The tables a load of their file puts back */
const FileTable g_fileTables_entity_characters_sera_sulphur_bottom_data[] = {
    {"DAT/ST4BT.BIN", (void *)&g_seraSulphurBottomStates, sizeof(g_seraSulphurBottomStates)},
    {"DAT/ST52T.BIN", (void *)&g_seraAfterGeetzBattleCollisionShape, sizeof(g_seraAfterGeetzBattleCollisionShape)},
    {"DAT/ST52T.BIN", (void *)&g_seraAfterGeetzBattleVariants, sizeof(g_seraAfterGeetzBattleVariants)},
    {0},
};
