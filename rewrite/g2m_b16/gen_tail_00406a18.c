/* GT PSP EBOOT 0x00406a18 - true tail call to 0x001e98b0. */
#include "g2m_b16.h"

u32 gen_tail_00406a18(void *value)
{
    (void)value;
    return gen_tailcallee_00406a18_001e98b0(((void *)value + -56));
}
