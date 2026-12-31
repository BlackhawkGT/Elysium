#include "audio_listener_formats.h"
#include "audio_spatial.h"
#include "scene_audio_listener.h"

/* 0x8001FDF4 */
void GetSequenceSpatialVector(AudioState *context, struct SequenceVector *out)
{
    switch (context->listenerFormat) {
        case 0:
            *out = (g_audioListenerPos != 0 ? g_audioListenerPos : &g_emptyAudioListener)->words;
            break;
        case 1:
            out->x = (uint32_t)(g_audioListenerPos != 0 ? g_audioListenerPos : &g_emptyAudioListener)->words.x << 16;
            out->y = (uint32_t)(g_audioListenerPos != 0 ? g_audioListenerPos : &g_emptyAudioListener)->words.y << 16;
            out->z = (uint32_t)(g_audioListenerPos != 0 ? g_audioListenerPos : &g_emptyAudioListener)->words.z << 16;
            break;
        case 2:
            out->x = (uint32_t)(g_audioListenerPos != 0 ? g_audioListenerPos : &g_emptyAudioListener)->shorts.x << 16;
            out->y = (uint32_t)(g_audioListenerPos != 0 ? g_audioListenerPos : &g_emptyAudioListener)->shorts.y << 16;
            out->z = (uint32_t)(g_audioListenerPos != 0 ? g_audioListenerPos : &g_emptyAudioListener)->shorts.z << 16;
            break;
    }
}

/* 0x80020E24 */
void SetAudioListener(void *position, void *rotation, unsigned char format)
{
    g_audioListenerPos = position;
    g_audioListenerRot = rotation;
    g_audioState.listenerFormat = format;
}
