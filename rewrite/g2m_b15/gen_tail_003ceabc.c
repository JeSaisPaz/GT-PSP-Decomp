/* GT PSP EBOOT 0x003ceabc - true tail call to 0x000fc0fc. */
#include "g2m_b15.h"

void gen_tail_003ceabc(GenTailObj_003ceabc *value)
{
    (void)value;
    gen_tailcallee_003ceabc_000fc0fc(((void *)value + -4));
    return;
}
