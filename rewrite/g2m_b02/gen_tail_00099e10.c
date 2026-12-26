/* GT PSP EBOOT 0x00099e10 - true tail call to 0x00099de8. */
#include "g2m_b02.h"

void gen_tail_00099e10(GenTailObj_00099e10 *value, void *value2)
{
    (void)value;
    (void)value2;
    gen_tailcallee_00099e10_00099de8(((void *)value + 4), value2);
    return;
}
