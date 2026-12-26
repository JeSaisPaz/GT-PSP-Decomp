/* GT PSP EBOOT 0x00408090 - true tail call to 0x001f2ef0. */
#include "g2m_b16.h"

void *gen_tail_00408090(GenTailObj_00408090 *value)
{
    (void)value;
    return gt_ptr_from_u32(gen_tailcallee_00408090_001f2ef0(((void *)value + -56)));
}
