/* GT PSP EBOOT 0x0031d9a0 - true tail call to 0x00378830. */
#include "g2m_b12.h"

void * gen_tail_0031d9a0(void *value, void *value2, u32 value3)
{
    (void)value;
    (void)value2;
    (void)value3;
    return gen_tailcallee_0031d9a0_00378830(value2, gen_arru8_004b13c4, value3);
}
