/* GT PSP EBOOT 0x003f92f8 - true tail call to 0x001afa18. */
#include "g2m_b15.h"

void *gen_tail_003f92f8(GenTailObj_003f92f8 *value)
{
    (void)value;
    return gt_ptr_from_u32(gen_tailcallee_003f92f8_001afa18(((void *)value + -56)));
}
