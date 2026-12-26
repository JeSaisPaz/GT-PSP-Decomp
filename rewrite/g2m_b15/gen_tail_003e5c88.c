/* GT PSP EBOOT 0x003e5c88 - true tail call to 0x00167a38. */
#include "g2m_b15.h"

void *gen_tail_003e5c88(GenTailObj_003e5c88 *value)
{
    (void)value;
    return gt_ptr_from_u32(gen_tailcallee_003e5c88_00167a38(((void *)value + -56)));
}
