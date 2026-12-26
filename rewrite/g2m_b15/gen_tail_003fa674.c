/* GT PSP EBOOT 0x003fa674 - true tail call to 0x001b5c7c. */
#include "g2m_b15.h"

void *gen_tail_003fa674(GenTailObj_003fa674 *value)
{
    (void)value;
    return gt_ptr_from_u32(gen_tailcallee_003fa674_001b5c7c(((void *)value + -56)));
}
