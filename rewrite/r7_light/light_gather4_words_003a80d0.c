/* GT PSP EBOOT 0x003a80d0 - gather four pointed-to words into dst[0..3]. */
#include "r7_light.h"

void light_gather4_words_003a80d0(u32 *dst, u32 *w0, u32 *w1, u32 *w2, u32 *w3)
{
    dst[0] = *w0;
    dst[1] = *w1;
    dst[2] = *w2;
    dst[3] = *w3;
}
