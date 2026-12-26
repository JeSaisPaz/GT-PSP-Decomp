/* GT PSP EBOOT 0x003260ec - convert hue/saturation/value to RGB. */
#include "r6_scene.h"

void r6_scene_hsv_to_rgb(float h, float s, float v, float *r_out, float *g_out, float *b_out)
{
    float q;
    float t;
    float sector_value;
    s32 sector;
    float fraction;

    if (s == 0.0f) {
        *b_out = v;
        *g_out = v;
        *r_out = v;
        return;
    }
    if (1.0f < h)
        h = h - 1.0f;
    if (h < 0.0f)
        h = h + 1.0f;
    sector_value = (1.0f - s) * v;
    sector = (s32)(h * 6.0f) % 6;
    fraction = h * 6.0f - (float)sector;
    t = v * (1.0f - s * fraction);
    q = v * (1.0f - s * (1.0f - fraction));
    switch (sector) {
    case 0:
        *r_out = v;
        *g_out = q;
        *b_out = sector_value;
        return;
    case 1:
        *r_out = t;
        *g_out = v;
        *b_out = sector_value;
        return;
    case 2:
        *r_out = sector_value;
        *g_out = v;
        *b_out = q;
        return;
    case 3:
        *r_out = sector_value;
        *g_out = t;
        *b_out = v;
        return;
    case 4:
        *r_out = q;
        *g_out = sector_value;
        *b_out = v;
        return;
    case 5:
        *r_out = v;
        *g_out = sector_value;
        *b_out = t;
    }
}
