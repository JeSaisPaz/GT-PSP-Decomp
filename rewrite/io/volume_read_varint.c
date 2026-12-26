/* GT PSP EBOOT 0x0030E268 - decode one bijective-base-128 varint from the ToC. */
#include "gtvol.h"

u32 volume_read_varint(GT_PTR32(const u8) *pp)
{
    const u8 *p;
    u32 b;
    u32 value;

    p = GT_LOAD_P(const u8, *pp);
    b = gtvol_sbox_0048ebc0[*p];
    value = b & 0x7Fu;
    while ((s8)b < 0) {
        p++;
        b = gtvol_sbox_0048ebc0[*p];
        value = (value + 1u) * 0x80u + (b & 0x7Fu);
    }
    GT_STORE_P(*pp, p + 1);
    return value;
}
