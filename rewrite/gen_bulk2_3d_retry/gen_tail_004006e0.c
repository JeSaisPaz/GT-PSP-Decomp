/* GT PSP EBOOT 0x004006e0 - true tail call to 0x003815e0. */
#include "gen_bulk2_3d_retry.h"

void * gen_tail_004006e0(void *value, void *value2)
{
    (void)value;
    (void)value2;
    return gen_tailcallee_004006e0_003815e0(((void *)value + 120), value2);
}
