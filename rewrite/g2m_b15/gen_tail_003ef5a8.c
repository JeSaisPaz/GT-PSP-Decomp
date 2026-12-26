/* GT PSP EBOOT 0x003ef5a8 - true tail call to 0x00197004. */
#include "g2m_b15.h"

u32 gen_tail_003ef5a8(void *value)
{
    (void)value;
    return gen_tailcallee_003ef5a8_00197004(((void *)value + -56));
}
