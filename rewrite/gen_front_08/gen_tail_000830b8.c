/* GT PSP EBOOT 0x000830b8 - true tail call to 0x000830a4. */
#include "gen_front_08.h"

u32 gen_tail_000830b8(u32 value)
{
    (void)value;
    return gen_tailcallee_000830b8_000830a4(value);
}
