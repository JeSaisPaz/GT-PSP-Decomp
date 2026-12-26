/* GT PSP EBOOT 0x003a6444 - initialise a 4-word record: two scalars then a copied pair. */
#include "r7_light.h"

u32 *light_set4_words_003a6444(u32 *out, u32 v0, u32 v1, u32 *tail_pair)
{
    u32 tail_lo;
    u32 tail_hi;

    tail_lo = tail_pair[0];
    tail_hi = tail_pair[1];
    out[0] = v0;
    out[1] = v1;
    out[3] = tail_hi;
    out[2] = tail_lo;
    return out;
}
