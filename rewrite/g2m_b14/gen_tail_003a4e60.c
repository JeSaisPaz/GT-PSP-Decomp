/* GT PSP EBOOT 0x003a4e60 - true tail call to 0x003a4e68. */
#include "g2m_b14.h"

u32 gen_tail_003a4e60(void *value)
{
    (void)value;
    return gen_tailcallee_003a4e60_003a4e68(((void *)value + -8));
}
