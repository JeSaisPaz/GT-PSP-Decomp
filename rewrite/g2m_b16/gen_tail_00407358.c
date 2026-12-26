/* GT PSP EBOOT 0x00407358 - true tail call to 0x001eb1f4. */
#include "g2m_b16.h"

void *gen_tail_00407358(GenTailObj_00407358 *value)
{
    (void)value;
    return gt_ptr_from_u32(gen_tailcallee_00407358_001eb1f4(((void *)value + -56)));
}
