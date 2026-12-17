#pragma once
// The cutscenes' subtitles, timed to the voice clip, one file for each clip and language in the subtitles folder
#include "platform/settings.h"

namespace subtitles {

// Reads the files on a thread of its own
void load();
// Whether a language's files were found, once they are read
bool found(Subtitles language);
// The language to show, or none
void use(Subtitles language);

}  // namespace subtitles

// Adds the line to show now to the frame the game has built
extern "C" void DrawSubtitles(void);
