#include "audio_sequence_timer.h"
#include "audio_sequence_events.h"
#include "audio_sequence_commands.h"

/* 0x8006ACB4 - the reader of each sequence event kind */
SequenceEventReader g_sequenceEventReaders[] = {
    ReadSequenceNoteOff,     ReadSequenceNoteOn, SkipSequenceEvent,     ReadSequenceControl,
    SetSequenceSampleSource, SkipSequenceEvent,  ReadSequencePitchBend,
};
