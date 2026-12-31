/* With Sound detail on Detailed, each character's sound effects play on mixer voices of their own (24 to 63), by
   the game's own channel rules run on that character's channels, while the game's channels go on unheard */
#include <math.h>
#include <string.h>

#include "angles.h"
#include "audio_initialize_data.h"
#include "audio_sequence_engine.h"
#include "audio_state.h"
#include "audio_voice_commands.h"
#include "audio_voice_parameters.h"
#include "camera.h"
#include "game_functions.h"
#include "game_globals.h"
#include "main_commands.h"
#include "main_resource_flags.h"
#include "main_resource_sound_dispatch.h"
#include "ps1_libspu.h"

/* One object more than voices, so a new object always finds a place */
enum { FIRST_SPARE_VOICE = 24, SPARE_VOICES = 40, OBJECTS = SPARE_VOICES + 1 };

/* How far the pitch moves, in 1000ths, for a sound another object starts in the same update, so the two don't merge
   into one */
enum { SAME_UPDATE_PITCH_SPREAD = 30 };

typedef struct ObjectSounds {
    const void *source; /* 0 for sounds asked for outside any object's update */
    SoundVoice channels[AUDIO_SOUND_VOICE_COUNT];
    uint8_t spares[AUDIO_SOUND_VOICE_COUNT]; /* the spare each channel plays on, counted from 1, or 0 */
    uint32_t keyOn; /* the channels that start at the end of this update, and those of them with reverb */
    uint32_t reverbOn;
} ObjectSounds;

static ObjectSounds s_objects[OBJECTS];

/* For each spare, the object and channel it plays for (or beside its channels) and how it starts */
static struct {
    ObjectSounds *object;
    int channel;
    int onChannel;   /* 0 for a sound that plays on beside the object's channels */
    unsigned update; /* the engine's update it was last taken in */
    int starts;      /* at the end of this update */
    SoundVoice sound;
    int distance;
    int reverb;
    int placed; /* it has a place in the world, which follows */
    EntityPosition place;
} s_spares[SPARE_VOICES];
static unsigned s_update;
static int s_updating;

/* The object whose channels stand in for the game's, and the game's own meanwhile */
static ObjectSounds *s_deciding;
static SoundVoice s_gameChannels[AUDIO_SOUND_VOICE_COUNT];
static uint8_t s_gameStatus[AUDIO_SOUND_VOICE_COUNT];

/* How many copies the sound asked for may play, 1 or its set's size, and the channel and distance it starts with
   on channels that are all free */
static int s_copies;
static int s_onFreeChannels;
static int s_freeChannel;
static int s_freeDistance;

/* The owner of each waiting request, in the queue's order, and that of the request just taken */
static const void *s_owners[MAIN_COMMAND_COUNT];
static const void *s_requestOwner;
static const void *s_named;
static const char s_namedOwners[3];

/* What made each object of the game's lists when a character did, so its shots, flames and blasts sound as its own */
enum { OBJECTS_IN_LISTS = 32 + 16 + 32 + 64 + 64 + 32 };
static struct {
    const void *object;
    const void *owner;
} s_made[OBJECTS_IN_LISTS];
static int s_madeNext;

static const void *owner_of(const void *object)
{
    int i;
    for (i = 0; i < OBJECTS_IN_LISTS; ++i) {
        if (s_made[i].object == object) {
            return s_made[i].owner;
        }
    }
    return object;
}

/* The owner the caller names, else that of the object whose turn it is in the game's lists */
static const void *owner_now(void)
{
    const void *object = FIObjectBeingUpdated();
    return s_named ? s_named : object ? owner_of(object) : 0;
}

/* An actor owns its sounds, and anything else made during MegaMan's or an object's update belongs to that one's
   owner */
void SoundObjectCreated(const void *object)
{
    const Actor *actor = object;
    const void *maker = s_named == &s_namedOwners[SOUND_OWNER_SCENE] ? 0 : owner_now();
    int i;
    for (i = 0; i < OBJECTS_IN_LISTS && s_made[i].object != object; ++i) {
    }
    if (i == OBJECTS_IN_LISTS) {
        i = s_madeNext++ % OBJECTS_IN_LISTS;
    }
    s_made[i].object = object;
    s_made[i].owner = (actor >= g_actors && actor < g_actors + 32) || !maker ? object : maker;
}

void BeginSoundOwner(int owner)
{
    s_named = &s_namedOwners[owner];
}

void EndSoundOwner(void)
{
    s_named = 0;
}

void HookSoundOwner(const void *command)
{
    const AudioCommand *queued = command;
    s_owners[queued - g_audioCommandQueue] = owner_now();
}

void ShiftSoundOwners(void)
{
    s_requestOwner = s_owners[0];
    memmove(&s_owners[0], &s_owners[1], sizeof(s_owners) - sizeof(s_owners[0]));
    s_owners[MAIN_COMMAND_COUNT - 1] = 0;
}

/* An object's number in the trace, by the order objects first ask, so it is the same in every run */
static int source_number(const void *source)
{
    static const void *known[256];
    static int count;
    int i;
    if (!source) {
        return 0;
    }
    for (i = 0; i < 256; ++i) {
        if (known[i] == source) {
            return i + 1;
        }
    }
    known[count % 256] = source;
    return count++ % 256 + 1;
}

void BeginSpareSoundUpdate(void)
{
    ++s_update;
    s_updating = 1;
}

static int spare_plays(int i)
{
    return s_spares[i].update == s_update || MixerVoiceSounding(FIRST_SPARE_VOICE + i);
}

static int has_voice(const ObjectSounds *object)
{
    int i;
    for (i = 0; i < SPARE_VOICES; ++i) {
        if (s_spares[i].object == object && (s_spares[i].onChannel || spare_plays(i))) {
            return 1;
        }
    }
    return 0;
}

/* The object's channels, or fresh ones in the place of an object that no longer plays */
static ObjectSounds *object_for(const void *source)
{
    ObjectSounds *unused = 0;
    int i;
    for (i = 0; i < OBJECTS; ++i) {
        if (!has_voice(&s_objects[i])) {
            unused = &s_objects[i];
        } else if (s_objects[i].source == source) {
            return &s_objects[i];
        }
    }
    memset(unused, 0, sizeof(*unused));
    unused->source = source;
    return unused;
}

/* A silent spare, else the quietest, leaving those taken in this update alone; -1 when all were */
static int take_spare(ObjectSounds *object, int channel, int onChannel)
{
    int i;
    int best = -1;
    int bestLevel = 0;
    for (i = 0; i < SPARE_VOICES; ++i) {
        const int level = MixerVoiceLevel(FIRST_SPARE_VOICE + i);
        if (s_spares[i].update != s_update && (best < 0 || level < bestLevel)) {
            best = i;
            bestLevel = level;
        }
    }
    if (best < 0) {
        return -1;
    }
    if (bestLevel != 0) {
        MixerNote("z%d;", FIRST_SPARE_VOICE + best);
    }
    if (s_spares[best].object && s_spares[best].onChannel) {
        s_spares[best].object->spares[s_spares[best].channel] = 0;
    }
    s_spares[best].object = object;
    s_spares[best].channel = channel;
    s_spares[best].onChannel = onChannel;
    s_spares[best].update = s_update;
    if (onChannel) {
        object->spares[channel] = (uint8_t)(best + 1);
    }
    return best;
}

/* How many copies of the sample the object plays, and one of them that plays beside its channels, or -1 */
static int copies_playing(const ObjectSounds *object, const SoundSample *sample, int *beside)
{
    int i;
    int copies = 0;
    *beside = -1;
    for (i = 0; i < SPARE_VOICES; ++i) {
        if (s_spares[i].object == object && s_spares[i].sound.sample == sample && spare_plays(i)) {
            ++copies;
            if (!s_spares[i].onChannel && *beside < 0) {
                *beside = i;
            }
        }
    }
    return copies;
}

/* A sound starting on an object's channel keeps its distance there, starts over a voice playing the same sound and
   leaves one playing a different sound */
void MuffleStartingSound(int channel, int distance)
{
    int spare;
    if (!s_deciding) {
        MuffleSoundVoice(channel, distance);
        return;
    }
    if (s_onFreeChannels) {
        s_freeChannel = channel;
        s_freeDistance = distance;
        return;
    }
    g_soundVoices[channel].distance = (int16_t)distance;
    spare = s_deciding->spares[channel] - 1;
    if (spare >= 0 && s_spares[spare].update != s_update && MixerVoiceSounding(FIRST_SPARE_VOICE + spare) &&
        s_spares[spare].sound.sample != g_soundVoices[channel].sample) {
        s_spares[spare].onChannel = 0;
        s_deciding->spares[channel] = 0;
        spare = -1;
    }
    if (spare < 0) {
        spare = take_spare(s_deciding, channel, 1);
    }
    if (spare >= 0) {
        s_spares[spare].update = s_update;
        s_spares[spare].distance = distance;
    }
}

/* The spare takes the sound the game has just set up on a channel, to start with the others at the update's end */
static void set_up_spare(int spare, const AudioState *state, int channel, int placed)
{
    s_spares[spare].starts = 1;
    s_spares[spare].sound = g_soundVoices[channel];
    s_spares[spare].reverb = (state->reverbOn >> channel) & 1;
    s_spares[spare].placed = placed;
    s_spares[spare].place.x.value = state->commandRecord.pair8.position.x;
    s_spares[spare].place.y.value = state->commandRecord.pair8.position.y;
    s_spares[spare].place.z.value = (int16_t)state->commandRecord.tail.fields.value;
}

/* Ends the object's copies of the sound beside its channels until no more than `most` play */
static void end_copies_beside(const ObjectSounds *object, const SoundSample *sample, int most)
{
    int beside;
    while (copies_playing(object, sample, &beside) > most && beside >= 0) {
        s_spares[beside].update = 0;
        MixerStopSpareVoice(FIRST_SPARE_VOICE + beside);
    }
}

/* A sound the object's rules refused because a different sound holds its channels plays anyway beside them,
   starting over there or up to its set's size */
static void play_beside_channels(ObjectSounds *object, AudioState *state, uint8_t *sound, int bank, int placed)
{
    const SoundSample *sample;
    int spare;
    int beside;
    int copies;
    memset(g_soundVoices, 0, sizeof(s_gameChannels));
    memset(g_soundVoiceStatus, 0, sizeof(s_gameStatus));
    state->keyOn = 0;
    state->reverbOn = 0;
    s_onFreeChannels = 1;
    s_freeChannel = -1;
    ProcessSequenceCommand(state, sound, bank);
    s_onFreeChannels = 0;
    if (s_freeChannel < 0) {
        return;
    }
    sample = g_soundVoices[s_freeChannel].sample;
    copies = copies_playing(object, sample, &beside);
    spare = object->spares[s_freeChannel] - 1;
    if (s_copies == 1) {
        /* Its own channel plays the same sound, which the game's rules keep */
        if (spare >= 0 && spare_plays(spare) && s_spares[spare].sound.sample == sample) {
            return;
        }
        spare = beside;
    } else if (copies >= s_copies) {
        return;
    } else {
        spare = -1;
    }
    if (spare < 0) {
        spare = take_spare(object, s_freeChannel, 0);
    }
    if (spare >= 0) {
        s_spares[spare].update = s_update;
        s_spares[spare].distance = s_freeDistance;
        set_up_spare(spare, state, s_freeChannel, placed);
        MixerNote("e%d;", FIRST_SPARE_VOICE + spare);
    }
}

/* Runs the game's own choice of channels on the requesting object's channels; the game's channels then take the
   request as on the PS1 unless it is past the game's distance, and only they play a looping sound (4) */
int PlayOnSpareVoices(void *context, uint8_t *sound, int bank, int distance)
{
    AudioState *state = context;
    const uint32_t keyOn = state->keyOn, keyOff = state->keyOff;
    const uint32_t reverbOn = state->reverbOn, reverbOff = state->reverbOff;
    const uint32_t looping = g_playingLoopingSounds;
    const uint8_t mono = g_monoSound;
    ObjectSounds *object;
    uint32_t started;
    uint32_t set;
    int channel;
    int placed;
    if (s_deciding || !g_soundDetailed || state->commandRecord.opcode == 4) {
        return 0;
    }
    object = object_for(s_requestOwner);
    s_copies = 1;
    if (sound[4] & 0x20) {
        for (s_copies = 0, set = ((uint32_t)sound[5] << (sound[4] & 0x1F)) >> 16 & 0xFF; set != 0; set >>= 1) {
            s_copies += set & 1;
        }
    }
    memcpy(s_gameChannels, g_soundVoices, sizeof(s_gameChannels));
    memcpy(s_gameStatus, g_soundVoiceStatus, sizeof(s_gameStatus));
    memcpy(g_soundVoices, object->channels, sizeof(object->channels));
    for (channel = 0; channel < AUDIO_SOUND_VOICE_COUNT; ++channel) {
        g_soundVoiceStatus[channel] =
            object->spares[channel] != 0 && MixerVoiceSounding(FIRST_SPARE_VOICE + object->spares[channel] - 1);
    }
    state->keyOn = object->keyOn;
    state->reverbOn = object->reverbOn;
    g_playingLoopingSounds = 0;
    /* A placed sound gets the same level on both sides, as the game gives it in mono; its direction comes later */
    placed = state->commandRecord.tail.fields.mode == 2 && !(sound[0] & 2) && !mono;
    g_monoSound = (uint8_t)(mono || placed);
    s_deciding = object;
    ProcessSequenceCommand(state, sound, bank);
    started = state->keyOn & ~object->keyOn;
    MixerNote("o%d:%x;", source_number(object->source), started);
    for (channel = 0; channel < AUDIO_SOUND_VOICE_COUNT; ++channel) {
        if (((started >> channel) & 1) && object->spares[channel] != 0) {
            set_up_spare(object->spares[channel] - 1, state, channel, placed);
            end_copies_beside(object, g_soundVoices[channel].sample, s_copies);
        }
    }
    object->keyOn = state->keyOn;
    object->reverbOn = state->reverbOn;
    memcpy(object->channels, g_soundVoices, sizeof(object->channels));
    /* A sound of one voice that didn't start was refused */
    if (started == 0 && (sound[0] & 0x0C) == 0) {
        play_beside_channels(object, state, sound, bank, placed);
    }
    s_deciding = 0;
    g_monoSound = mono;
    memcpy(g_soundVoices, s_gameChannels, sizeof(s_gameChannels));
    memcpy(g_soundVoiceStatus, s_gameStatus, sizeof(s_gameStatus));
    state->keyOn = keyOn;
    state->keyOff = keyOff;
    state->reverbOn = reverbOn;
    state->reverbOff = reverbOff;
    g_playingLoopingSounds = looping;
    return SoundPastGameLimit(distance);
}

/* Pans the voice by the sound's direction in the camera's view with equal power, the side following the sine as
   ProcessSequenceChannelData (0x8001F7E0) does */
static void pan_from_camera(int voice, const SoundVoice *sound, const EntityPosition *place)
{
    const EntityPosition *camera = (const EntityPosition *)&g_cameraState.position;
    const int level = sound->leftLevel * g_audioState.effectsVolume / AUDIO_MAX_VOLUME;
    const int toSound = GetHeadingTo(camera, place);
    /* Turned the way the game counts its listener's facing, from the target back to the camera */
    const int ahead = GetHeadingTo((const EntityPosition *)&g_cameraState.target, camera);
    const double side = g_sinTable64[((toSound - ahead) & ANGLE_MASK) >> 6] / 4096.0;
    const double angle = (1 - side) * (3.14159265358979323846 / 4);
    SpuSetVoiceVolume(voice, (short)(level * cos(angle)), (short)(level * sin(angle)));
}

/* 0 to 32767, apart from the game's random numbers */
static int random_number(void)
{
    static uint32_t seed = 1;
    seed = seed * 1103515245u + 12345u;
    return (int)(seed >> 16 & 0x7FFF);
}

/* Starts the objects' sounds together at the end of the engine's update as the game does its own; a sample that
   repeats plays on the game's channel, where the game stops it */
void EndSpareSoundUpdate(void)
{
    int started[SPARE_VOICES];
    int i;
    int j;
    int count = 0;
    int playing = 0;
    for (i = 0; i < SPARE_VOICES; ++i) {
        if (!s_spares[i].starts) {
            continue;
        }
        s_spares[i].starts = 0;
        if (MixerSampleRepeats(s_spares[i].sound.sample->address)) {
            if (s_spares[i].onChannel) {
                s_spares[i].object->spares[s_spares[i].channel] = 0;
            }
            s_spares[i].object = 0;
            s_spares[i].onChannel = 0;
            s_spares[i].update = 0;
            continue;
        }
        /* Keyed off, set up and keyed on, in the engine's own order */
        MixerReleaseSpareVoice(FIRST_SPARE_VOICE + i);
        ApplySoundVoiceParameters(&s_spares[i].sound, FIRST_SPARE_VOICE + i);
        if (s_spares[i].placed) {
            pan_from_camera(FIRST_SPARE_VOICE + i, &s_spares[i].sound, &s_spares[i].place);
        }
        /* Another object starts the same sound in this update */
        for (j = 0; j < count && (s_spares[started[j]].sound.sample != s_spares[i].sound.sample ||
                                  s_spares[started[j]].object == s_spares[i].object); ++j) {
        }
        if (j < count) {
            MixerTuneSpareVoice(FIRST_SPARE_VOICE + i, random_number() % (2 * SAME_UPDATE_PITCH_SPREAD + 1) -
                                                           SAME_UPDATE_PITCH_SPREAD);
        }
        started[count++] = i;
        MuffleSoundVoice(FIRST_SPARE_VOICE + i, s_spares[i].distance);
        MixerStartSpareVoice(FIRST_SPARE_VOICE + i, s_spares[i].reverb);
    }
    for (i = 0; i < OBJECTS; ++i) {
        s_objects[i].keyOn = 0;
        s_objects[i].reverbOn = 0;
    }
    if (count != 0) {
        for (i = 0; i < SPARE_VOICES; ++i) {
            playing += spare_plays(i);
        }
        MixerNote("v%d;", playing);
    }
    s_updating = 0;
}

/* Keyed off outside the engine's update, the game's channels stop for good, so the objects' sounds on them are let
   go too */
void ReleaseSpareVoices(uint32_t channels)
{
    int i;
    if (s_updating) {
        return;
    }
    for (i = 0; i < SPARE_VOICES; ++i) {
        if (s_spares[i].object && ((channels >> s_spares[i].channel) & 1)) {
            MixerReleaseSpareVoice(FIRST_SPARE_VOICE + i);
        }
    }
}
