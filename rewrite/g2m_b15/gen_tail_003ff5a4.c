/* GT PSP EBOOT 0x003ff5a4 - true tail call to 0x001cc358. */
#include "g2m_b15.h"

void *gen_tail_003ff5a4(GenTailObj_003ff5a4 *value)
{
    (void)value;
    return gt_ptr_from_u32(gen_tailcallee_003ff5a4_001cc358(((void *)value + -56)));
}
