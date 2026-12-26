/* GT PSP EBOOT 0x003fe60c - true tail call to 0x003815e0. */
#include "gen_bulk2_3d_retry.h"

void * gen_tail_003fe60c(void *value, void *value2)
{
    (void)value;
    (void)value2;
    return gen_tailcallee_003fe60c_003815e0(((void *)value + 336), value2);
}
