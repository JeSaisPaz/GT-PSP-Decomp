/* GT PSP EBOOT 0x004030e4 - true tail call to 0x001d774c. */
#include "g2m_b16.h"

void *gen_tail_004030e4(GenTailObj_004030e4 *value)
{
    (void)value;
    return gt_ptr_from_u32(gen_tailcallee_004030e4_001d774c(((void *)value + -56)));
}
