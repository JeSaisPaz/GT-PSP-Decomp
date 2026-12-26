/* GT PSP EBOOT 0x0040594c - true tail call to 0x001e2758. */
#include "g2m_b16.h"

void *gen_tail_0040594c(GenTailObj_0040594c *value)
{
    (void)value;
    return gt_ptr_from_u32(gen_tailcallee_0040594c_001e2758(((void *)value + -56)));
}
