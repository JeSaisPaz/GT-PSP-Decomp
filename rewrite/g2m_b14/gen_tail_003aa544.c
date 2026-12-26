/* GT PSP EBOOT 0x003aa544 - true tail call to 0x000a5b30. */
#include "g2m_b14.h"

u32 gen_tail_003aa544(GenTailObj_003aa544 *value)
{
    (void)value;
    return gen_tailcallee_003aa544_000a5b30(((void *)value + -4));
}
