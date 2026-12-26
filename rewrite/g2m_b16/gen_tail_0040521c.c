/* GT PSP EBOOT 0x0040521c - true tail call to 0x001deee4. */
#include "g2m_b16.h"

void *gen_tail_0040521c(GenTailObj_0040521c *value)
{
    (void)value;
    return gt_ptr_from_u32(gen_tailcallee_0040521c_001deee4(((void *)value + -56)));
}
