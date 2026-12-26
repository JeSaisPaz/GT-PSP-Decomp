/* GT PSP EBOOT 0x0040ad7c - true tail call to 0x001f93f4. */
#include "g2m_b16.h"

void *gen_tail_0040ad7c(GenTailObj_0040ad7c *value)
{
    (void)value;
    return gt_ptr_from_u32(gen_tailcallee_0040ad7c_001f93f4(((void *)value + -56)));
}
