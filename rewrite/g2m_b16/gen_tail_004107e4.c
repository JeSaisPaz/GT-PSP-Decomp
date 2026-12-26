/* GT PSP EBOOT 0x004107e4 - true tail call to 0x0020a050. */
#include "g2m_b16.h"

void *gen_tail_004107e4(GenTailObj_004107e4 *value)
{
    (void)value;
    return gt_ptr_from_u32(gen_tailcallee_004107e4_0020a050(((void *)value + -56)));
}
