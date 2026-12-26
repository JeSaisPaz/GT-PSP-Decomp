/* GT PSP EBOOT 0x0032d5f4 - true tail call to 0x0032d41c. */
#include "g2m_b12.h"

void gen_tail_0032d5f4(u32 value, u32 value2, u32 value3, u32 value4, void *value5)
{
    (void)value;
    (void)value2;
    (void)value3;
    (void)value4;
    (void)value5;
    gen_tailcallee_0032d5f4_0032d41c(gen_data_00565160, value2, value3, value4, value5);
}
