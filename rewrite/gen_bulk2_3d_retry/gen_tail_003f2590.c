/* GT PSP EBOOT 0x003f2590 - true tail call to 0x003815e0. */
#include "gen_bulk2_3d_retry.h"

void * gen_tail_003f2590(void *value, void *value2)
{
    (void)value;
    (void)value2;
    return gen_tailcallee_003f2590_003815e0(((void *)value + 296), value2);
}
