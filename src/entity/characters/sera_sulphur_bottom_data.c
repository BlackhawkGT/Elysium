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
