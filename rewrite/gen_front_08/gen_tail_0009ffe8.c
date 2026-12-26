/* GT PSP EBOOT 0x0009ffe8 - true tail call to 0x000a1968. */
#include "gen_front_08.h"

u32 gen_tail_0009ffe8(void *value, u32 value2)
{
    (void)value;
    (void)value2;
    return gen_tailcallee_0009ffe8_000a1968(((void *)value + 8), value2);
}
