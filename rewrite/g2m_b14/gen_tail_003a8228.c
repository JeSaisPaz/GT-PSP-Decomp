/* GT PSP EBOOT 0x003a8228 - true tail call to 0x00099610. */
#include "g2m_b14.h"

void gen_tail_003a8228(u32 value)
{
    (void)value;
    gen_tailcallee_003a8228_00099610(value);
    return;
}
