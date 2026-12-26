/* GT PSP EBOOT 0x003fe250 - true tail call to 0x001c70c0. */
#include "g2m_b15.h"

void *gen_tail_003fe250(GenTailObj_003fe250 *value)
{
    (void)value;
    return gt_ptr_from_u32(gen_tailcallee_003fe250_001c70c0(((void *)value + -56)));
}
