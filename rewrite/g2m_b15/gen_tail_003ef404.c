/* GT PSP EBOOT 0x003ef404 - true tail call to 0x00196794. */
#include "g2m_b15.h"

void *gen_tail_003ef404(GenTailObj_003ef404 *value)
{
    (void)value;
    return gt_ptr_from_u32(gen_tailcallee_003ef404_00196794(((void *)value + -56)));
}
