/* GT PSP EBOOT 0x00092ed8 - true tail call to 0x00092d94. */
#include "g2s_split.h"

void gen_tail_00092ed8(void *object1)
{
    gen_tailcallee_00092ed8_00092d94(gt_u32_from_ptr(object1));
    return;
}
