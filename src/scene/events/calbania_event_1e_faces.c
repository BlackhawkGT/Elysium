#include "face_animation.h"

/* 0x80108834 in DAT/ST1FT.BIN */
FaceStep g_calbaniaEvent1EPlayerEyeAnimation0[] = {
    FACE_SHOW_STOP(20, 3),
};

/* 0x80108838 in DAT/ST1FT.BIN */
FaceStep g_calbaniaEvent1EPlayerEyeAnimation1[] = {
    FACE_SHOW(20, 3),
    FACE_SHOW(22, 3),
    FACE_SHOW(21, 3),
    FACE_SHOW_STOP(24, 3),
};

/* 0x8010884C in DAT/ST1F01T.BIN */
FaceAnimation g_calbaniaEvent1EPlayerEyeAnimations[] = {
    /* 0 */ g_calbaniaEvent1EPlayerEyeAnimation0,
    /* 1 */ g_calbaniaEvent1EPlayerEyeAnimation1,
};

/* 0x80108848 in DAT/ST1FT.BIN */
FaceStep g_calbaniaEvent1EPlayerMouthAnimation0[] = {
    FACE_SHOW_STOP(20, 3),
};

/* 0x80108854 in DAT/ST1F01T.BIN */
FaceAnimation g_calbaniaEvent1EPlayerMouthAnimations[] = {
    /* 0 */ g_calbaniaEvent1EPlayerMouthAnimation0,
};
