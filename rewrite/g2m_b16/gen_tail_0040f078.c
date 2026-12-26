/* GT PSP EBOOT 0x0040f078 - true tail call to 0x00204ef8. */
#include "g2m_b16.h"

void *gen_tail_0040f078(GenTailObj_0040f078 *value)
{
    (void)value;
    return gt_ptr_from_u32(gen_tailcallee_0040f078_00204ef8(((void *)value + -56)));
}
