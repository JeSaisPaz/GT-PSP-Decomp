/* GT PSP EBOOT 0x0037b148 - build a 256-byte scanset table from a character class */
#include "r7_libc.h"

const s8 *libc_sccl_0037b148(u8 *tab, const s8 *fmt)
{
    s32 c;
    s32 start;
    s32 end;
    s32 i;
    const s8 *p;
    s8 ch;
    u8 negate;

    c = fmt[0];
    p = fmt + 1;
    negate = (u8)(c == '^');
    if (negate) {
        c = fmt[1];
        p = fmt + 2;
    }
    for (i = 0; i != 0x100; i++)
        tab[i] = negate;
    if (c == 0)
        return p - 1;
    for (;;) {
        start = c;
        tab[start] = (u8)(1 - negate);
        ch = *p;
        for (;;) {
            end = (s32)ch;
            if (end != '-') {
                if (end == ']')
                    return p + 1;
                if (end == 0)
                    return p;
                c = end;
                p = p + 1;
                break;
            }
            end = (s32)p[1];
            if (end == ']' || end < start) {
                p = p + 1;
                c = '-';
                break;
            }
            p = p + 2;
            for (i = start + 1; i <= end; i++)
                tab[i] = (u8)(1 - negate);
            start = end;
            ch = *p;
        }
    }
}
