/* GT PSP EBOOT 0x003f0398 - true tail call to 0x0019a1a8. */
#include "g2m_b15.h"

void *gen_tail_003f0398(GenTailObj_003f0398 *value)
{
    (void)value;
    return gt_ptr_from_u32(gen_tailcallee_003f0398_0019a1a8(((void *)value + -56)));
}
