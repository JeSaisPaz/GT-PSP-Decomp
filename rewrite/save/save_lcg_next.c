/* GT PSP EBOOT 0x0033637C - LCG/bit-mix step used as the additive key in payload scrambling. */
#include "save.h"

u32 save_lcg_next(u32 *state)
{
    u32 next = *state * 0x11u + 0x11u;
    u32 v, w;
    v = ((next >> 1) & 0x55555555u) | ((next & 0x55555555u) << 1);
    v = ((v >> 2) & 0x33333333u) | ((v & 0x33333333u) << 2);
    v = ((v >> 4) & 0x0F0F0F0Fu) | ((v & 0x0F0F0F0Fu) << 4);
    w = ((v >> 8) & 0x00FF00FFu) | ((v & 0x00FF00FFu) << 8);
    v = (v & 0x00FF0000u) | (((w & 0xFFFFu) | (((v >> 8) & 0xFFu) << 16)) >> 8);
    w = ((w >> 16) << 24) | v;
    v = v * 0x100u + w + 0x101u;
    *state = next;
    return w ^ ((v >> 16) + v * 0x10000u);
}
