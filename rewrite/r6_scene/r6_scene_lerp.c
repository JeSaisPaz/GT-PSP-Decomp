/* GT PSP EBOOT 0x00324fcc - linear interpolation between a and b by c. */
#include "r6_scene.h"

float r6_scene_lerp(float a, float b, float c)
{
    return a + c * (b - a);
}
