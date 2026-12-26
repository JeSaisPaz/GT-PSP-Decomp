/* GT PSP EBOOT 0x00441cb8 - true tail call to 0x00441cc0. */
#include "g2r_owners.h"

void * gen_tail_00441cb8(GenTailObj_00441cb8 *value)
{
    (void)value;
    return gen_tailcallee_00441cb8_00441cc0(((void *)value + -40));
}
