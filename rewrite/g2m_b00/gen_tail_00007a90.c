/* GT PSP EBOOT 0x00007a90 - true tail call to 0x000079d8. */
#include "g2m_b00.h"

u32 gen_tail_00007a90(GenTailObj_00007a90 *value)
{
    (void)value;
    return gen_tailcallee_00007a90_000079d8(value->f_e8);
}
