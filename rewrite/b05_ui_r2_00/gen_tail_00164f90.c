/* GT PSP EBOOT 0x00164f90 - true tail call to 0x003815e0. */
#include "b05_ui_r2_00.h"

void * gen_tail_00164f90(void *value, void *value2)
{
    (void)value;
    (void)value2;
    return gen_tailcallee_00164f90_003815e0(((void *)value + 204), value2);
}
