/* GT PSP EBOOT 0x003eda54 - true tail call to 0x001938c8. */
#include "g2m_b15.h"

void *gen_tail_003eda54(GenTailObj_003eda54 *value)
{
    (void)value;
    return gt_ptr_from_u32(gen_tailcallee_003eda54_001938c8(((void *)value + -56)));
}
