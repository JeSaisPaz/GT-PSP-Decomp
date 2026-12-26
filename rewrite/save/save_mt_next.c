/* GT PSP EBOOT 0x0031AEF0 - MT19937 tempering and output. */
#include "save.h"

u32 save_mt_next(GtMtState *st)
{
    u32 idx = st->index;
    u32 v;
    if (((s32) idx) >= 624) {
        save_mt_twist(st);
        idx = st->index;
    }
    v = st->mt[idx];
    st->index = idx + 1;
    v ^= v >> 11;
    v ^= (v << 7) & 0x9D2C5680u;
    v ^= (v << 15) & 0xEFC60000u;
    v ^= v >> 18;
    return v;
}
