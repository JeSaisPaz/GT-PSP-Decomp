/* GT PSP EBOOT 0x003a99ac - true tail call to 0x003a99b4. */
#include "g2m_b14.h"

u32 gen_tail_003a99ac(void *value)
{
    (void)value;
    return gen_tailcallee_003a99ac_003a99b4(((void *)value + -4));
}
