/* GT PSP EBOOT 0x000785d4 - true tail call to 0x000782bc. */
#include "g2m_b01.h"

void gen_tail_000785d4(GenTailObj_000785d4 *value, void *value2)
{
    (void)value;
    (void)value2;
    gen_tailcallee_000785d4_000782bc(value->f_4, value2);
    return;
}
