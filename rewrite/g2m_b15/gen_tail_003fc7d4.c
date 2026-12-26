/* GT PSP EBOOT 0x003fc7d4 - true tail call to 0x001beca8. */
#include "g2m_b15.h"

void *gen_tail_003fc7d4(GenTailObj_003fc7d4 *value)
{
    (void)value;
    return gt_ptr_from_u32(gen_tailcallee_003fc7d4_001beca8(((void *)value + -56)));
}
