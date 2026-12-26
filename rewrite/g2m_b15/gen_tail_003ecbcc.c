/* GT PSP EBOOT 0x003ecbcc - true tail call to 0x00191ea0. */
#include "g2m_b15.h"

void gen_tail_003ecbcc(GenTailObj_003ecbcc *value, u32 value2, u32 value3)
{
    (void)value;
    (void)value2;
    (void)value3;
    gen_tailcallee_003ecbcc_00191ea0(((void *)value + -56), value2, value3);
    return;
}
