/* GT PSP EBOOT 0x00448abc - true tail call to 0x0030e6bc. */
#include "p3_v10_r8u_t08.h"

u32 p3v10_tail_00448abc(void *value, u32 value2, u32 value3)
{
  (void) value2;
    (void)value;
    return (u32) p3v10_tailcallee_00448abc_0030e6bc(((void *)value + -160), value2, value3);
}
