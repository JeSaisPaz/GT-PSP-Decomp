/* GT PSP EBOOT 0x0031AD7C - MT19937 init_genrand: mt[0]=seed, mt[i]=1812433253*(mt[i-1]^(mt[i-1]>>30))+i. */
#include "../../../../rewrite/save/save.h"

void save_mt_seed(GtMtState *st, u32 seed)
{
    u32 i;
    st->mt[0] = seed;
    st->index = 1;
    for (i = 1; i < 624; i++) {
        u32 x = st->mt[(s32) (i - 1)];
        st->mt[i] = i + (u32)((u64)(x ^ (x >> 30)) * 0x6C078965u);
    }
    st->index = 624;
}
