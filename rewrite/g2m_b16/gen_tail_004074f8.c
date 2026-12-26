/* GT PSP EBOOT 0x004074f8 - true tail call to 0x001f0640. */
#include "g2m_b16.h"

void *gen_tail_004074f8(GenTailObj_004074f8 *value)
{
    (void)value;
    return gt_ptr_from_u32(gen_tailcallee_004074f8_001f0640(((void *)value + -56)));
}
