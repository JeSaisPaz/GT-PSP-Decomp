/* GT PSP EBOOT 0x003ec6b0 - true tail call to 0x00186a8c. */
#include "g2m_b15.h"

void *gen_tail_003ec6b0(GenTailObj_003ec6b0 *value)
{
    (void)value;
    return gt_ptr_from_u32(gen_tailcallee_003ec6b0_00186a8c(((void *)value + -56)));
}
