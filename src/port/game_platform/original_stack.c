/* The copy of the PS1's stack that a few updates read where their code never set a value */

#include <stdint.h>

#include "actor_animation_views.h"
#include "collision_cell_tests.h"
#include "entity.h"
#include "game_globals.h"
#include "gameplay_state.h"
#include "model_part_transform_views.h"
#include "scene_geometry_packets.h"
#include "shadow_queue.h"

#include "game_platform/objects.h"


int g_originalStackWriter;
uint32_t g_originalStack[0x38];
/* The x and y of a dying Midosu's last move (Midosu_DieAndDropPickups), which UpdateMidosu leaves where the PS1 does */
uint32_t g_midosuDyingMove[2];

uint32_t ReadOriginalStack(uint32_t address)
{
    return FixingOriginalBugs() ? 0 : ORIGINAL_STACK(address);
}

static uint32_t original_address(int list, const uint8_t *entity)
{
    const ObjectListLayout *layout = &g_objectLists[list];
    return layout->original + (uint32_t)((entity - layout->first) / layout->size) * layout->originalSize;
}

uint32_t OriginalActorAddress(const void *actor)
{
    return original_address(OBJECT_ACTORS, actor);
}

uint32_t OriginalObjectAddress(const void *object)
{
    return original_address(OBJECT_OBJECTS, object);
}

uint32_t OriginalSmallEntityAddress(const void *entity)
{
    return original_address(OBJECT_SMALL_ENTITIES, entity);
}

/* AddShadow looks up the floor while its queue has room and the entity stands on no other */
int ShadowLooksUpFloor(struct EntityBody *entity)
{
    return g_queuedShadowsEnd < &g_queuedShadows[QUEUED_SHADOW_COUNT] && entity->onEntity == 0;
}

void WriteOriginalStackForShadowFloor(void *entity, uint32_t at, uint32_t first, uint32_t second)
{
    struct EntityBody *const body = entity;
    if (ShadowLooksUpFloor(body)) {
        ORIGINAL_STACK_PAIR(at, first, second);
    }
}

void WriteOriginalStackForSnowRabbitShadow(void *rabbit)
{
    struct EntityBody *const body = rabbit;
    if (ShadowLooksUpFloor(body)) {
        ORIGINAL_STACK(0x1F800360) = 0x160;
        ORIGINAL_STACK(0x1F800364) = 0;
        ORIGINAL_STACK(0x1F800368) = 0;
    }
}

void WriteOriginalStackAfterDistance(uint32_t at, const EntityPositionData *from, const EntityPositionData *to,
                                     uint32_t return_address)
{
    ORIGINAL_STACK_PAIR(at, (uint16_t)(from->components.x.parts.units - to->components.x.parts.units), return_address);
}

void WriteOriginalStackAfterObjectMove(const void *object, const EntityPositionData *position, uint32_t from_z)
{
    ORIGINAL_STACK_PAIR(0x1F800348, (uint32_t)position->components.z.value - from_z, OriginalObjectAddress(object));
}

void WriteOriginalStackAfterMidosuHit(int hit_result)
{
    if (hit_result > 0) {
        ORIGINAL_STACK(0x1F800378) =
            g_currentStage == 0x44 ? 0x800EA46C : g_currentStage == 0x50 ? 0x800F2C3C : 0x800EDBDC;
    }
}

/* Only Nino Ruins C and Mother Zone B have a Midosu to read these. The return addresses are from their stage files (US
   DAT/ST37T.BIN and ST44T.BIN). */
void WriteOriginalStackAfterMessageTrigger(const void *trigger, int opened)
{
    uint32_t stage = g_gameplayState.location.bytes.stage;
    if (stage != 0x37 && stage != 0x44) {
        return;
    }
    switch (((const uint8_t *)trigger)[6]) {
        case 0:
            /* SwitchToMessage's saved return, once the box opened */
            if (opened >= 0) {
                ORIGINAL_STACK(0x1F800370) = 0x800486AC;
            }
            break;
        case 1:
        case 2:
            /* OpenMessageBox saves the trigger twice and its return */
            ORIGINAL_STACK(0x1F800370) = OriginalSmallEntityAddress(trigger);
            ORIGINAL_STACK(0x1F800374) = OriginalSmallEntityAddress(trigger);
            ORIGINAL_STACK(0x1F800378) = stage == 0x37 ? 0x800F8E50 : 0x800EB5F0;
            break;
        case 7:
            /* ShowMessageWhenFlagsMatch's count of matching flags */
            ORIGINAL_STACK(0x1F800378) = 3;
            break;
    }
}

static uint32_t rootTransformCallerStack;
static uint32_t rootTransformCallerS4;
static uint32_t rootTransformCallerS6;

void SetOriginalStackRootTransformCaller(uint32_t stack, uint32_t s4, uint32_t s6)
{
    g_originalStackWriter = WRITER_DEFENSE_PLATFORM_ANIMATION;
    rootTransformCallerStack = stack;
    rootTransformCallerS4 = s4;
    rootTransformCallerS6 = s6;
}

/* The rotation as RotMatrixYXZ_gte writes it, in words with its last number as a halfword. Through MulMatrix that
   number is a whole word with the other half from the GTE, which isn't copied. */
void WriteOriginalStackAfterRootTransform(const struct EntityMatrix *matrix)
{
    const int16_t(*m)[3] = matrix->rotation;
    uint32_t at = 0x1F800370;
    int words = 3;
    switch (g_originalStackWriter) {
        case WRITER_ACTOR_ANIMATION:
            break;
        case WRITER_TOWNSPERSON_ANIMATION:
            at = 0x1F800368;
            break;
        case WRITER_DEFENSE_PLATFORM_ANIMATION:
            words = 4;
            g_originalStackWriter = 0;
            if (g_gameplayState.location.bytes.stage != 0x16) {
                return;
            }
            /* UpdateAnimationRootTransform takes 72 bytes and keeps the matrix 24 bytes up. ApplyAnimatedModelTransform
               takes 104 bytes under it and saves s4 80 bytes up, s6 88 and the frame pointer 96. */
            at = rootTransformCallerStack - 72 + 24;
            ORIGINAL_STACK(rootTransformCallerStack - 72 - 104 + 80) = rootTransformCallerS4;
            ORIGINAL_STACK(rootTransformCallerStack - 72 - 104 + 88) = rootTransformCallerS6;
            ORIGINAL_STACK(rootTransformCallerStack - 72 - 104 + 96) = ORIGINAL_FRAME_POINTER;
            break;
        default:
            return;
    }
    ORIGINAL_STACK(at) = (uint16_t)m[0][0] | (uint32_t)(uint16_t)m[0][1] << 16;
    ORIGINAL_STACK(at + 4) = (uint16_t)m[0][2] | (uint32_t)(uint16_t)m[1][0] << 16;
    ORIGINAL_STACK(at + 8) = (uint16_t)m[1][1] | (uint32_t)(uint16_t)m[1][2] << 16;
    if (words == 4) {
        ORIGINAL_STACK(at + 12) = (uint16_t)m[2][0] | (uint32_t)(uint16_t)m[2][1] << 16;
        ORIGINAL_STACK(at + 16) = (ORIGINAL_STACK(at + 16) & 0xFFFF0000u) | (uint16_t)m[2][2];
    }
}

/* FindFloorHeightAt's 88 bytes keep the entity, the shadow queue's end at 0x1F800070, AddShadow's flags, mode and
   scale, the update's s5 to s7 and fp, and the return into GetEntityFloorHeight. GetEntityFloorHeight's 24 bytes
   above keep the entity and the return into AddShadow, and the floor lookup saves its fall distance in their argument
   space. */
void WriteOriginalStackBeforeShadow(void *entity, int flags, int scale, int mode, int updateFrame)
{
    EntityBody *body = entity;
    if (g_gameplayState.location.bytes.stage != 0x16 || !ShadowLooksUpFloor(body)) {
        return;
    }
    const uint32_t height = 0x1F8003E0u - (uint32_t)updateFrame - 40 - 24, floor = height - 88;
    const uint32_t me = OriginalActorAddress(entity);
    ORIGINAL_STACK(floor + 48) = me;
    ORIGINAL_STACK(floor + 52) = 0x1F800070;
    ORIGINAL_STACK(floor + 56) = (uint32_t)flags;
    ORIGINAL_STACK(floor + 60) = (uint32_t)mode;
    ORIGINAL_STACK(floor + 64) = (uint32_t)scale;
    if (updateFrame == 40) {
        ORIGINAL_STACK(floor + 68) = 0;
        ORIGINAL_STACK(floor + 72) = 0;
    }
    ORIGINAL_STACK(floor + 80) = ORIGINAL_FRAME_POINTER;
    ORIGINAL_STACK(floor + 84) = 0x800B13EC;
    ORIGINAL_STACK(height + 8) = (uint32_t)(body->position.components.y.parts.units - body->previousPosition.y.parts.units);
    ORIGINAL_STACK(height + 16) = me;
    ORIGINAL_STACK(height + 20) = 0x8003B2D0;
}

void UpdateBirdbot_Variant1(Actor *self);

void ReadDefensePlatformFractions(struct EntityPosition *position, uint32_t at)
{
    if (FixingOriginalBugs() || g_gameplayState.location.bytes.stage != 0x16) {
        return;
    }
    position->x.parts.fraction = (uint16_t)ORIGINAL_STACK(at);
    position->z.parts.fraction = (uint16_t)ORIGINAL_STACK(at + 8);
}

/* UpdateBirdbot_Variant1 takes 64 bytes and UpdateBirdbot_Variant0 40 */
void ReadOriginalStackForBirdbotTarget(const Actor *birdbot, struct EntityPosition *target, int below)
{
    const uint32_t frame = g_actorTypes[birdbot->type][birdbot->subtype] == UpdateBirdbot_Variant1 ? 64 : 40;
    ReadDefensePlatformFractions(target, 0x1F8003E0u - frame - (uint32_t)below);
}

/* GetPointAlongModelPart copies the part's matrix 16 bytes into its frame */
void WriteOriginalStackAfterPartPoint(uint32_t at, void *object, int part)
{
    const ModelPartGroupMatrices *group = GetModelPartGroup(object, part >> 2);
    for (int i = 0; i < 8; ++i) {
        ORIGINAL_STACK(at + 4 * i) = group->matrices[part & 3].v[i];
    }
}

int RunCellBoxTest(int type, void *box, int kind)
{
    const CollisionShape *const shape = box;
    const int hit = g_cellShapeCollisionTests[type](box, kind);
    ORIGINAL_STACK_FOR(WRITER_LEOPORDO_MOVE, 0x1F800300, ORIGINAL_STACK_HALVES(shape->maxX, shape->minX));
    return hit;
}

int RunCellBoxTestOnLine(int type, void *box, int kind, uint32_t s0)
{
    if (type < 2) {
        ORIGINAL_STACK_FOR(WRITER_STRAIGHT_BULLET, 0x1F800350, s0);
    }
    return RunCellBoxTest(type, box, kind);
}

void WriteOriginalStackBeforeFloorSearch(int fallDistance)
{
    ORIGINAL_STACK_FOR(WRITER_ACTOR_SHADOW, 0x1F800370, ORIGINAL_FRAME_POINTER);
    ORIGINAL_STACK_FOR(WRITER_ACTOR_SHADOW, 0x1F800374, 0x800B13EC);
    ORIGINAL_STACK_FOR(WRITER_MIDOSU_FLOOR, 0x1F800378, (uint32_t)fallDistance);
}

void WriteOriginalStackAfterSweepOffset(int x, int y)
{
    ORIGINAL_STACK_FOR(WRITER_STRAIGHT_BULLET, 0x1F800348, ORIGINAL_STACK_HALVES(y, x));
    ORIGINAL_STACK_FOR(WRITER_PLAYER_MOVE, 0x1F800318, ORIGINAL_STACK_HALVES(y, x));
}

void WriteOriginalStackAfterPlayerInput(int readsController)
{
    ORIGINAL_STACK(0x1F800390) = ORIGINAL_PLAYER_ADDRESS;
    ORIGINAL_STACK(0x1F800394) = readsController ? ORIGINAL_CONTROLLER_ADDRESS : ORIGINAL_PLAYER_ADDRESS;
    ORIGINAL_STACK(0x1F800398) = ORIGINAL_GAME_LOOP_S2;
    ORIGINAL_STACK(0x1F800360) =
        g_player.secondaryAnimationParts == 1 || g_player.secondaryAnimationParts == 3 ? 0x1F800160 : 0x1F8000E0;
    ORIGINAL_STACK(0x1F800368) = 0x80110800;
    ORIGINAL_STACK(0x1F800370) = (g_player.weaponFireFlags & 0x80) ? 0x800405BC : 0x800405FC;
}

void WriteOriginalStackLoopRegisters(uint32_t at)
{
    ORIGINAL_STACK(at) = 0;
    ORIGINAL_STACK(at + 8) = ORIGINAL_FRAME_POINTER;
}

void WriteOriginalStackAfterMapCollision(uint32_t at, uint32_t mover)
{
    ORIGINAL_STACK(at) = mover;
    ORIGINAL_STACK(at + 8) = ORIGINAL_MAP_COLLISION_RETURN;
}

void WriteOriginalStackAfterPoseDecode(uint32_t at, const void *actor, uint32_t s2)
{
    if ((((const Actor *)actor)->currentFrame->status & 0x90) == 0x10) {
        ORIGINAL_STACK(at - 8) = ORIGINAL_EVENT_SCENE_ADDRESS;
        ORIGINAL_STACK(at) = 0;
        ORIGINAL_STACK(at + 8) = 0x8003F8A8;
    } else {
        ORIGINAL_STACK(at) = OriginalActorAddress(actor);
        ORIGINAL_STACK(at + 8) = s2;
    }
}
