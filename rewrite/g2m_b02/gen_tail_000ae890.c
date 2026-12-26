/* GT PSP EBOOT 0x000ae890 - true tail call to 0x000ae814. */
#include "g2m_b02.h"

void gen_tail_000ae890(GenTailObj_000ae890 *value, u32 value2, u32 value3)
{
    (void)value;
    (void)value2;
    (void)value3;
    gen_tailcallee_000ae890_000ae814(value->f_4, value2, value3);
    return;
}
