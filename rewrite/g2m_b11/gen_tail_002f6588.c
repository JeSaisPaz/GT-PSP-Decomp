/* GT PSP EBOOT 0x002f6588 - true tail call to 0x002f63e8. */
#include "g2m_b11.h"

u32 gen_tail_002f6588(GenTailObj_002f6588 *value)
{
    (void)value;
    return gen_tailcallee_002f6588_002f63e8(((void *)value + 44));
}
