/* GT PSP EBOOT 0x003a6488 - initialise a 5-word record: three scalars then a copied pair. */
#include "r7_light.h"

u32 *light_set5_words_003a6488(u32 *out, u32 v0, u32 v1, u32 v2, u32 *tail_pair)
{
    u32 tail_lo;
    u32 tail_hi;

    tail_lo = tail_pair[0];
    tail_hi = tail_pair[1];
    out[0] = v0;
    out[1] = v1;
    out[2] = v2;
    out[4] = tail_hi;
    out[3] = tail_lo;
    return out;
}
