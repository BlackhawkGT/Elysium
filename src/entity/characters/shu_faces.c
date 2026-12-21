#include "face_animation.h"

/* 0x800FA13C in DAT/ST31T.BIN */
FaceStep g_shuEyeAnimation0[] = {
    FACE_SHOW_STOP(0, 3),
};

/* 0x800FA144 in DAT/ST31T.BIN */
FaceStep g_shuEyeAnimation1[] = {
    FACE_SHOW(0, 6),
    FACE_SHOW(2, 3),
    FACE_SHOW(1, 3),
    FACE_SHOW_LOOP(0, 80),
};

/* 0x800FA1D0 in DAT/ST31T.BIN */
FaceStep g_shuEyeAnimation2[] = {
    FACE_SHOW_STOP(3, 3),
};

/* 0x800FA1D4 in DAT/ST31T.BIN */
FaceStep g_shuEyeAnimation3[] = {
    FACE_SHOW_STOP(3, 80),
};

/* 0x800FA20C in DAT/ST31T.BIN */
FaceStep g_shuEyeAnimation4[] = {
    FACE_SHOW_STOP(4, 4),
};

/* 0x800FA214 in DAT/ST31T.BIN */
FaceStep g_shuEyeAnimation5[] = {
    FACE_SHOW_STOP(5, 4),
};

/* 0x800FA28C in DAT/ST31T.BIN */
/* 0x801037D8 in DAT/ST1F01T.BIN */
FaceAnimation g_shuEyeAnimations[] = {
    /* 0 */ g_shuEyeAnimation0,
    /* 1 */ g_shuEyeAnimation1,
    /* 2 */ g_shuEyeAnimation2,
    /* 3 */ g_shuEyeAnimation3,
    /* 4 */ g_shuEyeAnimation4,
    /* 5 */ g_shuEyeAnimation5,
};

/* 0x800FA140 in DAT/ST31T.BIN */
FaceStep g_shuMouthAnimation0[] = {
    FACE_SHOW_STOP(0, 3),
};

/* 0x800FA154 in DAT/ST31T.BIN */
FaceStep g_shuMouthAnimation1[] = {
    FACE_SHOW(0, 3),      FACE_SHOW(2, 3), FACE_SHOW(1, 25), FACE_SHOW(0, 15), FACE_SHOW(2, 4),  FACE_SHOW(0, 4),
    FACE_SHOW(1, 4),      FACE_SHOW(0, 4), FACE_SHOW(2, 4),  FACE_SHOW(3, 4),  FACE_SHOW(1, 4),  FACE_SHOW(2, 4),
    FACE_SHOW(0, 4),      FACE_SHOW(1, 4), FACE_SHOW(0, 4),  FACE_SHOW(2, 4),  FACE_SHOW(0, 16), FACE_SHOW(2, 4),
    FACE_SHOW(0, 4),      FACE_SHOW(1, 4), FACE_SHOW(0, 4),  FACE_SHOW(2, 4),  FACE_SHOW(3, 4),  FACE_SHOW(1, 4),
    FACE_SHOW(0, 4),      FACE_SHOW(2, 4), FACE_SHOW(0, 4),  FACE_SHOW(1, 4),  FACE_SHOW(0, 4),  FACE_SHOW(3, 20),
    FACE_SHOW_STOP(0, 4),
};

/* 0x800FA1D8 in DAT/ST31T.BIN */
FaceStep g_shuMouthAnimation2[] = {
    FACE_SHOW(0, 18), FACE_SHOW(2, 15), FACE_SHOW(0, 8),      FACE_SHOW(2, 4), FACE_SHOW(0, 4),
    FACE_SHOW(1, 4),  FACE_SHOW(0, 4),  FACE_SHOW(2, 4),      FACE_SHOW(3, 4), FACE_SHOW(1, 4),
    FACE_SHOW(0, 4),  FACE_SHOW(2, 8),  FACE_SHOW_STOP(0, 4),
};

/* 0x800FA210 in DAT/ST31T.BIN */
FaceStep g_shuMouthAnimation3[] = {
    FACE_SHOW_STOP(4, 4),
};

/* 0x800FA218 in DAT/ST31T.BIN */
FaceStep g_shuMouthAnimation4[] = {
    FACE_SHOW(4, 10), FACE_SHOW(7, 4), FACE_SHOW(5, 4), FACE_SHOW(6, 4), FACE_SHOW(5, 4),      FACE_SHOW(7, 4),
    FACE_SHOW(6, 4),  FACE_SHOW(7, 4), FACE_SHOW(5, 4), FACE_SHOW(6, 4), FACE_SHOW(5, 4),      FACE_SHOW(7, 4),
    FACE_SHOW(4, 20), FACE_SHOW(7, 4), FACE_SHOW(5, 4), FACE_SHOW(6, 4), FACE_SHOW(5, 4),      FACE_SHOW(7, 4),
    FACE_SHOW(6, 4),  FACE_SHOW(7, 4), FACE_SHOW(5, 4), FACE_SHOW(6, 4), FACE_SHOW(5, 4),      FACE_SHOW(7, 4),
    FACE_SHOW(6, 4),  FACE_SHOW(7, 4), FACE_SHOW(5, 4), FACE_SHOW(6, 4), FACE_SHOW_STOP(0, 4),
};

/* 0x800FA2A4 in DAT/ST31T.BIN */
/* 0x801037F0 in DAT/ST1F01T.BIN */
FaceAnimation g_shuMouthAnimations[] = {
    /* 0 */ g_shuMouthAnimation0,
    /* 1 */ g_shuMouthAnimation1,
    /* 2 */ g_shuMouthAnimation2,
    /* 3 */ g_shuMouthAnimation3,
    /* 4 */ g_shuMouthAnimation4,
};
