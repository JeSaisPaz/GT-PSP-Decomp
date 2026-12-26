/* GT PSP EBOOT 0x0040af28 - true tail call to 0x001fac18. */
#include "g2m_b16.h"

void *gen_tail_0040af28(GenTailObj_0040af28 *value)
{
    (void)value;
    return gt_ptr_from_u32(gen_tailcallee_0040af28_001fac18(((void *)value + -56)));
}
