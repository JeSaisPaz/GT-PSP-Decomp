/* GT PSP EBOOT 0x0031aff8 - interpret a 32-bit value divided by 2^32 as a float. */
#include "r6_scene.h"

float r6_scene_bits_to_float(u32 bits)
{
    u32 word = 0;
    float result;

    if (bits != 0u) {
        u32 exponent = 126u - (u32)__builtin_clz(bits);

        word = (exponent << 23) | ((bits << ((0u - exponent) & 31u)) >> 9);
    }
    __builtin_memcpy(&result, &word, sizeof result);
    return result;
}
