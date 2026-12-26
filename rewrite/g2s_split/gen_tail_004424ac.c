/* GT PSP EBOOT 0x004424ac - true tail call to 0x0044236c. */
#include "g2s_split.h"

u32 gen_tail_004424ac(void *object1, void *object2)
{
    return gen_tailcallee_004424ac_0044236c(gt_u32_from_ptr(object1), gt_u32_from_ptr(object2));
}
