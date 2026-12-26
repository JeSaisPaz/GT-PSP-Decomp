/* GT PSP EBOOT 0x003d9738 - true tail call to 0x00125610. */
#include "g2m_b15.h"

u32 gen_tail_003d9738(GenTailObj_003d9738 *value, void *object2)
{
    (void)value;
    return gen_tailcallee_003d9738_00125610(((void *)value + -4), object2);
}
