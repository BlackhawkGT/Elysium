#include "game_functions.h"
#include "entity_model_attach.h"
#include "entity_model_parts.h"
#include "model_resource_views.h"
#include "model_animation.h"

#define MOUTH_TEXTURE_COORD_MASK 0x007F0000

/* 0x8003DFA0 */
int AttachEntityModelDefault(void *object)
{
    uint8_t variant = 0;
    return AttachEntityModel(object, &variant);
}

/* 0x8003DFC4 */
int AttachEntityModelVariant(void *object, const uint8_t *variant)
{
    return AttachEntityModel(object, variant);
}

/* 0x8003DFE4 */
int AttachEntityModel(void *object, const uint8_t *variant)
{
    uint8_t *base = g_modelData;
    int count = ((ModelResourceDirectory *)base)->count;
    int family = GetEntityPool(((EntityHeader *)object)->index);
    unsigned selector = (((EntityHeader *)object)->spawnFlags >> 3 ^ 1) & 1;
    uint8_t *entryBytes = base + sizeof(((ModelResourceDirectory *)base)->count);
    ModelResourceDirectoryEntry *entry;
    uint8_t *descriptor;
    uint8_t *hierarchy;
    uint32_t packed;
    int i;
    for (i = 0; i < count; ++i, entryBytes += sizeof(ModelResourceDirectoryEntry)) {
        entry = (ModelResourceDirectoryEntry *)entryBytes;
        if (family == (entry->poolAndSet & 0xF0) && selector == (entry->poolAndSet & 15) &&
            ((EntityHeader *)object)->type == entry->type && (!variant || *variant == entry->variant)) {
            descriptor = base + entry->modelOffset;
            switch (family) {
                case 0x20:
                    ((Actor *)object)->model = descriptor;
                    ((Actor *)object)->poses = (uint32_t *)(base + entry->poseSetsOffset);
                    ((Actor *)object)->animations = (uint32_t *)(base + entry->animationsOffset);
                    ((Actor *)object)->jointPositions =
                        (int16_t *)(base + ((ModelResourceDescriptor *)descriptor)->jointPositionsOffset);
                    ((ActorModelAttachData *)object)->counts.word = ((ModelResourceDescriptorData *)descriptor)->counts;
                    ((Actor *)object)->meshTextures =
                        (uint32_t *)(base + ((ModelResourceDescriptor *)descriptor)->texturesOffset);
                    ((Actor *)object)->modelCollisionShapes =
                        (base + ((ModelResourceDescriptor *)descriptor)->collisionShapesOffset);
                    hierarchy = base + ((ModelResourceDescriptor *)descriptor)->hierarchyOffset;
                    CopyWords(hierarchy, ((Actor *)object)->parts, ((Actor *)object)->partCount);
                    ((Actor *)object)->jointCount = hierarchy[1];
                    if (((ModelResourceDescriptor *)descriptor)->flags & 1) {
                        ((EntityHeader *)object)->flags |= 8;
                        ((Actor *)object)->vertexColors[0] =
                            (uintptr_t)base + ((ModelResourceDescriptor *)descriptor)->vertexColorsOffset[0];
                        ((Actor *)object)->vertexColors[1] =
                            (uintptr_t)base + ((ModelResourceDescriptor *)descriptor)->vertexColorsOffset[1];
                        ((Actor *)object)->vertexColors[2] =
                            (uintptr_t)base + ((ModelResourceDescriptor *)descriptor)->vertexColorsOffset[2];
                    } else {
                        ((Actor *)object)->vertexColors[2] = 0x84333333;
                        ((Actor *)object)->vertexColors[1] = 0x84333333;
                        ((Actor *)object)->vertexColors[0] = 0x84333333;
                    }
                    if (((ModelResourceDescriptor *)descriptor)->flags & 2)
                        ((EntityHeader *)object)->flags |= ENTITY_FULL_FOG;
                    ((Actor *)object)->partGroups = 0;
                    ReserveModelPartGroups(object, (((int)((Actor *)object)->jointCount - 1) >> 2) + 1);
                    ((Actor *)object)->mediumDetailDistance =
                        (int16_t)((int16_t)((ModelResourceDescriptorData *)descriptor)->distanceBits.medium >> 2);
                    ((Actor *)object)->lowDetailDistance =
                        (int16_t)((int16_t)((ModelResourceDescriptorData *)descriptor)->distanceBits.low >> 2);
                    ((Actor *)object)->scale.x = ((ModelResourceDescriptor *)descriptor)->scale[0];
                    ((Actor *)object)->scale.y = ((ModelResourceDescriptor *)descriptor)->scale[1];
                    ((Actor *)object)->scale.z = ((ModelResourceDescriptor *)descriptor)->scale[2];
                    ((Actor *)object)->tint = 0x4210;
                    packed = ((ModelResourceDescriptor *)descriptor)->faceTextureWord;
                    ((ActorModelAttachData *)object)->appearance.word = 0x00404040;
                    ((Actor *)object)->faceTextures[0] = ((packed & 0x7F) << 16) | ((packed & 0x7F00) << 15);
                    ((Actor *)object)->faceTextures[1] =
                        (packed & MOUTH_TEXTURE_COORD_MASK) | ((packed & 0x7F000000) >> 1);
                    break;
                case 0x10:
                case 0x40:
                    ((EntityHeader *)object)->flags |= ENTITY_MODEL_ATTACHED;
                    ((EntityHeader *)object)->engineFlags |= ENGINE_DRAW_MODEL;
                case 0x60:
                case 0x80:
                    ((Model *)object)->model = descriptor;
                    ((Model *)object)->meshTexturesData.meshTextures =
                        (uint32_t *)(base + ((ModelResourceDescriptor *)descriptor)->texturesOffset);
                    ((Model *)object)->modelCollisionShapesData.modelCollisionShapes =
                        (base + ((ModelResourceDescriptor *)descriptor)->collisionShapesOffset);
                    if (((ModelResourceDescriptor *)descriptor)->flags & 1) {
                        ((EntityHeader *)object)->flags |= 8;
                        ((Model *)object)->vertexColors[0] =
                            (uintptr_t)base + ((ModelResourceDescriptor *)descriptor)->vertexColorsOffset[0];
                        ((Model *)object)->vertexColors[1] =
                            (uintptr_t)base + ((ModelResourceDescriptor *)descriptor)->vertexColorsOffset[1];
                        ((Model *)object)->vertexColors[2] =
                            (uintptr_t)base + ((ModelResourceDescriptor *)descriptor)->vertexColorsOffset[2];
                    } else {
                        ((Model *)object)->vertexColors[2] = 0x84333333;
                        ((Model *)object)->vertexColors[1] = 0x84333333;
                        ((Model *)object)->vertexColors[0] = 0x84333333;
                    }
                    if (((ModelResourceDescriptor *)descriptor)->flags & 2)
                        ((EntityHeader *)object)->flags |= ENTITY_FULL_FOG;
                    ((Model *)object)->mediumDetailDistance =
                        (int16_t)((int16_t)((ModelResourceDescriptorData *)descriptor)->distanceBits.medium >> 2);
                    ((Model *)object)->lowDetailDistance =
                        (int16_t)((int16_t)((ModelResourceDescriptorData *)descriptor)->distanceBits.low >> 2);
                    ((Model *)object)->scale.x = ((ModelResourceDescriptor *)descriptor)->scale[0];
                    ((Model *)object)->scale.y = ((ModelResourceDescriptor *)descriptor)->scale[1];
                    ((Model *)object)->scale.z = ((ModelResourceDescriptor *)descriptor)->scale[2];
                    ((Model *)object)->tint = 0x4210;
                    ((ModelAttachData *)object)->appearance.word = 0x00404040;
                    break;
            }
            return 1;
        }
    }
    if (family == 0x20)
        ((Actor *)object)->partGroups = 0;
    return 0;
}