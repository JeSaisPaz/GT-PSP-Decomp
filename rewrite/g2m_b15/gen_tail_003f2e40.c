/* GT PSP EBOOT 0x003f2e40 - true tail call to 0x001a0c18. */
#include "g2m_b15.h"

void *gen_tail_003f2e40(GenTailObj_003f2e40 *value)
{
    (void)value;
    return gt_ptr_from_u32(gen_tailcallee_003f2e40_001a0c18(((void *)value + -56)));
}
