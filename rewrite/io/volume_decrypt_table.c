/* GT PSP EBOOT 0x0030E22C - S-box substitution of a ToC/header buffer: dst[i] = sbox[src[i]]. */
#include "gtvol.h"

void volume_decrypt_table(u8 *dst, const u8 *src, u32 len)
{
    u32 i;

    if (len == 0)
        return;
    i = 0;
    do
        dst[i] = gtvol_sbox_0048ebc0[src[i]];
    while (++i != len);
}
