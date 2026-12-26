/* GT PSP EBOOT 0x0031ADE8 - MT19937 twist (mag01 = {0, 0x9908B0DF} from 0x48F344). */
#include "save.h"

void save_mt_twist(GtMtState *st)
{
    u32 i;
    for (i = 0; i < 624; i++) {
        u32 y = (st->mt[i] & 0x80000000u) | (st->mt[(i + 1) % 624] & 0x7FFFFFFFu);
        u32 mag = gt_save_mt_mag_0048f344[y & 1u];
        st->mt[i] = st->mt[(i + 397) % 624] ^ (y >> 1) ^ mag;
    }
    st->index = 0;
}
