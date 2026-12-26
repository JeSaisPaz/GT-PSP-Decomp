/* GT PSP EBOOT 0x003a1174 - copy three words (Vec3) from src to dst. */
#include "r7_light.h"

void light_vec3_copy_003a1174(u32 *dst, u32 *src)
{
    dst[0] = src[0];
    dst[1] = src[1];
    dst[2] = src[2];
}
