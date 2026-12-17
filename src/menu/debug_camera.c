#include "menu_camera.h"
#include "angles.h"

/* 0x801D8094 */
void AdjustMenuCamera(void)
{
    int side = 0;
    int forward = 0;
    int speed = 32;
    Camera *camera = &g_cameraState;
    uint16_t held = g_controller0.held;

    if (held & PAD_SQUARE) {
        speed = 128;
    }
    if (held & PAD_R1) {
        camera->view.yaw = ((uint16_t)camera->view.yaw + speed) & ANGLE_MASK;
    }
    if (held & PAD_L1) {
        camera->view.yaw = ((uint16_t)camera->view.yaw - speed) & ANGLE_MASK;
    }
    if (held & PAD_CIRCLE) {
        if (held & PAD_DOWN) {
            camera->view.pitch = ((uint16_t)camera->view.pitch - (speed >> 1)) & ANGLE_MASK;
        }
        if (held & PAD_UP) {
            camera->view.pitch = ((uint16_t)camera->view.pitch + (speed >> 1)) & ANGLE_MASK;
        }
        if (held & PAD_RIGHT) {
            camera->view.yaw = ((uint16_t)camera->view.yaw + speed) & ANGLE_MASK;
        }
        if (held & PAD_LEFT) {
            camera->view.yaw = ((uint16_t)camera->view.yaw - speed) & ANGLE_MASK;
        }
    } else if (held & PAD_TRIANGLE) {
        if (held & PAD_DOWN) {
            camera->view.distance = (uint16_t)camera->view.distance + (speed << 1);
        }
        if (held & PAD_UP) {
            camera->view.distance = (uint16_t)camera->view.distance - (speed << 1);
        }
    } else {
        int angle;
        int16_t cosine;
        int16_t sine;
        int sideX;
        int sideZ;
        int forwardZ;
        int forwardX;

        if (held & PAD_UP) {
            forward = speed;
        }
        if (held & PAD_DOWN) {
            forward = -speed;
        }
        if (held & PAD_RIGHT) {
            side = speed;
        }
        if (held & PAD_LEFT) {
            side = -speed;
        }
        angle = ((uint16_t)camera->view.yaw & ANGLE_MASK) * 2;
        cosine = (rcossin_tbl + 1)[angle];
        sideX = side * cosine;
        sine = rcossin_tbl[angle];
        sideZ = -side * sine;
        forwardZ = forward * cosine;
        forwardX = forward * sine;
        camera->target.z = (uint32_t)camera->target.z + ((sideZ + forwardZ) >> 12);
        camera->target.x = (uint32_t)camera->target.x + ((sideX + forwardX) >> 12);
    }
    SetOrbitCamera(&camera->target.x, camera->view.distance, camera->view.yaw, camera->view.pitch, camera->view.roll);
}
