/* GT PSP EBOOT 0x00406a08 - true tail call to 0x001e938c. */
#include "g2m_b16.h"

u32 gen_tail_00406a08(void *value)
{
    (void)value;
    return gen_tailcallee_00406a08_001e938c(((void *)value + -56));
}
