/* GT PSP EBOOT 0x0027cf14 - true tail call to 0x0027458c. */
#include "g2m_b09.h"

u32 gen_tail_0027cf14(void *value, void *value2, void *value3)
{
    (void)value;
    (void)value2;
    (void)value3;
    return gen_tailcallee_0027cf14_0027458c(value, gen_arru8_004f2fa8, 2u, value3);
}
