/* GT PSP EBOOT 0x00324e04 - float remainder, wrapping negative results by the modulus. */
#include "r6_scene.h"

float r6_scene_fmod_wrap(float value, float modulus, u8 wrap)
{
    float result = value - modulus * (float)(s32)(value / modulus);

    if ((u8)wrap != 0 && value < 0.0f)
        result += modulus;
    return result;
}
