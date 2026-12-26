/* GT PSP EBOOT 0x000ae304 - true tail call to 0x000ae238. */
#include "g2m_b02.h"

void gen_tail_000ae304(GenTailObj_000ae304 *value)
{
    (void)value;
    gen_tailcallee_000ae304_000ae238(value->f_4);
    return;
}
