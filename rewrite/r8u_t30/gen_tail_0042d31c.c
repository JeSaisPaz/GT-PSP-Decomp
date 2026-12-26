/* GT PSP EBOOT 0x0042d31c - true tail call to 0x0029d9dc. */
#include "r8u_t30.h"

void *gen_tail_0042d31c(void *value, u32 value2)
{
    (void)value;
    (void)value2;
    return gen_tailcallee_0042d31c_0029d9dc(value, value2);
}
