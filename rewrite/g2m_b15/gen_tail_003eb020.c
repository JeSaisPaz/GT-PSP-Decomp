/* GT PSP EBOOT 0x003eb020 - true tail call to 0x0017bc48. */
#include "g2m_b15.h"

void *gen_tail_003eb020(GenTailObj_003eb020 *value)
{
    (void)value;
    return gt_ptr_from_u32(gen_tailcallee_003eb020_0017bc48(((void *)value + -56)));
}
