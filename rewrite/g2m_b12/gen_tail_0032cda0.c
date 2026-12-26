/* GT PSP EBOOT 0x0032cda0 - true tail call to 0x0032cd64. */
#include "g2m_b12.h"

void gen_tail_0032cda0(u32 value, u32 value2, u32 value3, u32 value4, void *object5)
{
    (void)value;
    (void)value2;
    (void)value3;
    gen_tailcallee_0032cda0_0032cd64(gen_data_00565160, value2, value3, value4, object5);
}
