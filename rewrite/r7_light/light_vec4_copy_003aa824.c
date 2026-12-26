/* GT PSP EBOOT 0x003aa824 - copy four words (Vec4/quat) from src to dst. */
#include "r7_light.h"

void light_vec4_copy_003aa824(u32 *dst, u32 *src)
{
    dst[0] = src[0];
    dst[1] = src[1];
    dst[2] = src[2];
    dst[3] = src[3];
}
