/* GT PSP EBOOT 0x00305298 - copy ten words in two 4-word blocks followed by two words. */
#include "r6_scene.h"

void r6_scene_copy_ten_words(u32 *dst, const u32 *src)
{
    u32 w0 = src[0];
    u32 w1 = src[1];
    u32 w2 = src[2];
    u32 w3 = src[3];

    dst[0] = w0;
    dst[1] = w1;
    dst[2] = w2;
    dst[3] = w3;
    w0 = src[4];
    w1 = src[5];
    w2 = src[6];
    w3 = src[7];
    dst[4] = w0;
    dst[5] = w1;
    dst[6] = w2;
    dst[7] = w3;
    dst[8] = src[8];
    dst[9] = src[9];
}
