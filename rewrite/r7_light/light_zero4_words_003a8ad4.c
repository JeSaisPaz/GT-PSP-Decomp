/* GT PSP EBOOT 0x003a8ad4 - clear four words (Vec4/quat) at dst; original stores +0xC first. */
#include "r7_light.h"

void light_zero4_words_003a8ad4(u32 *dst)
{
    dst[3] = 0;
    dst[0] = 0;
    dst[1] = 0;
    dst[2] = 0;
}
