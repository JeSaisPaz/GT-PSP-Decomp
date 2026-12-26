/* GT PSP EBOOT 0x0017a6a4 - true tail call to 0x003815e0. */
#include "p2r2_b05_00.h"

void * gen_tail_0017a6a4(void *value, void *value2)
{
    (void)value;
    (void)value2;
    return gen_tailcallee_0017a6a4_003815e0(((void *)value + 480), value2);
}
