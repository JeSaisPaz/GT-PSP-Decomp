/* GT PSP EBOOT 0x003b40fc - true tail call to 0x000c0f9c. */
#include "g2m_b14.h"

u32 gen_tail_003b40fc(GenTailObj_003b40fc *value, u32 value2)
{
    (void)value;
    (void)value2;
    return gt_fpu_bits(gen_tailcallee_003b40fc_000c0f9c(((void *)value + -12), value2));
}
