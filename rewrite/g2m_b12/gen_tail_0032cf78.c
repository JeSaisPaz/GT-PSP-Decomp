/* GT PSP EBOOT 0x0032cf78 - true tail call to 0x0032cdac. */
#include "g2m_b12.h"

void gen_tail_0032cf78(u32 value, u32 value2, void *value3, u32 value4, u32 value5)
{
    (void)value;
    (void)value2;
    (void)value3;
    (void)value4;
    (void)value5;
    gen_tailcallee_0032cf78_0032cdac(gen_data_00565160, value2, value3, value4, value5);
}
