#ifndef MML2_CALLBACKS_H
#define MML2_CALLBACKS_H

#include "handler_tables.h"
#include "scalar_types.h"

typedef void (*SceneStateCallback)(void *);

struct StageEventState;

/* An area update: each stage calls the one for the current area every frame. */
typedef void (*StageAreaUpdate)(struct StageEventState *state);

#endif
