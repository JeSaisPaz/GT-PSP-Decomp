/* GT PSP EBOOT 0x0040bb70 - true tail call to 0x001fe7c8. */
#include "g2m_b16.h"

void *gen_tail_0040bb70(GenTailObj_0040bb70 *value)
{
    (void)value;
    return gt_ptr_from_u32(gen_tailcallee_0040bb70_001fe7c8(((void *)value + -56)));
}
