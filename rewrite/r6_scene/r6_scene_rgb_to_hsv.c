/* GT PSP EBOOT 0x00325ecc - convert RGB to hue/saturation/value. */
#include "r6_scene.h"

void r6_scene_rgb_to_hsv(float r, float g, float b, float *h_out, float *s_out, float *v_out)
{
    float max;
    float min;
    float delta;
    float saturation;
    float hue;

    if (g < r) {
        if (b < r)
            max = r;
        else
            max = b;
    } else {
        if (b < g)
            max = g;
        else
            max = b;
    }
    if (r < g) {
        if (r < b)
            min = r;
        else
            min = b;
    } else {
        if (g < b)
            min = g;
        else
            min = b;
    }
    delta = max - min;
    saturation = 0.0f;
    *v_out = max;
    if (max != 0.0f)
        saturation = delta / max;
    hue = 0.0f;
    *s_out = saturation;
    *h_out = 0.0f;
    if (saturation != 0.0f) {
        if (max == r)
            *h_out = (g - b) / delta;
        else if (max == g)
            *h_out = (b - r) / delta + 2.0f;
        else if (max == b)
            *h_out = (r - g) / delta + 4.0f;
        hue = *h_out;
        hue = hue * 60.0f;
        *h_out = hue;
        if (hue < 0.0f) {
            hue = hue + 360.0f;
            *h_out = hue;
        }
    }
    *h_out = hue / 360.0f;
}
