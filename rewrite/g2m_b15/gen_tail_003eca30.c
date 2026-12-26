/* GT PSP EBOOT 0x003eca30 - true tail call to 0x001901f0. */
#include "g2m_b15.h"

void *gen_tail_003eca30(GenTailObj_003eca30 *value)
{
    (void)value;
    return gt_ptr_from_u32(gen_tailcallee_003eca30_001901f0(((void *)value + -56)));
}
