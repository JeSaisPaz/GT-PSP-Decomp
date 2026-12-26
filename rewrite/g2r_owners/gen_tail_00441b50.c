/* GT PSP EBOOT 0x00441b50 - true tail call to 0x00441b58. */
#include "g2r_owners.h"

void * gen_tail_00441b50(GenTailObj_00441b50 *value)
{
    (void)value;
    return gen_tailcallee_00441b50_00441b58(((void *)value + -212));
}
