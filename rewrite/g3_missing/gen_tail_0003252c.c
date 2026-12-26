/* GT PSP EBOOT 0x0003252c - true tail call to 0x000322ac. */
#include "g3_missing.h"

u32 gen_tail_0003252c(void *value, u32 value2, u32 value3, u32 value4)
{
    (void)value;
    (void)value2;
    (void)value3;
    (void)value4;
    return gen_tailcallee_0003252c_000322ac(value, value2, value3, value4, gen_arru8_004edb68);
}
