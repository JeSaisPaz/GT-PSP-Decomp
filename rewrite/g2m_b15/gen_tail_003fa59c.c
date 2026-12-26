/* GT PSP EBOOT 0x003fa59c - true tail call to 0x001b32f4. */
#include "g2m_b15.h"

void *gen_tail_003fa59c(GenTailObj_003fa59c *value)
{
    (void)value;
    return gt_ptr_from_u32(gen_tailcallee_003fa59c_001b32f4(((void *)value + -56)));
}
