/* GT PSP EBOOT 0x002c54b8 - true tail call to 0x002d1098. */
#include "g2m_b11.h"

void gen_tail_002c54b8(u32 value, void *value2, void *value3)
{
    (void)value;
    (void)value2;
    (void)value3;
    gen_tailcallee_002c54b8_002d1098(value2, value3);
}
