/* GT PSP EBOOT 0x002f1394 - build the reflection matrix I - p n^T / (n . p). */
#include "r6_scene.h"

void r6_scene_reflect_matrix(float *out, const float *normal, const float *plane)
{
    float inv = 1.0f / (normal[0] * plane[0] + normal[1] * plane[1] + normal[2] * plane[2]);
    float nx = normal[0] * inv;
    float ny = normal[1] * inv;
    float nz = normal[2] * inv;

    out[0] = 1.0f - plane[0] * nx;
    out[1] = 0.0f - ny * plane[0];
    out[2] = 0.0f - nz * plane[0];
    out[3] = 0.0f;
    out[4] = 0.0f - nx * plane[1];
    out[5] = 1.0f - ny * plane[1];
    out[6] = 0.0f - nz * plane[1];
    out[7] = 0.0f;
    out[8] = 0.0f - nx * plane[2];
    out[9] = 0.0f - ny * plane[2];
    out[10] = 1.0f - nz * plane[2];
    out[11] = 0.0f;
    out[12] = 0.0f - nx * plane[3];
    out[13] = 0.0f - ny * plane[3];
    out[14] = 0.0f - nz * plane[3];
    out[15] = 1.0f;
}
