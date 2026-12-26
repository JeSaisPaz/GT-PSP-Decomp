/* GT PSP EBOOT 0x002ef270 - blend two half-summed inputs. */
#include "r6_scene.h"

float r6_scene_quad_mix(float a, float b, float c, float d, float e)
{
    float n = (b + c) * a * 0.5f;
    float m = (d + e) * 0.5f;

    return (n - m) / (n * m + 1.0f);
}
