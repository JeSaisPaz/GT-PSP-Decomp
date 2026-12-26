/* GT PSP EBOOT 0x000844f0 - true tail call to 0x000844d4. */
#include "gen_front_08.h"

u32 gen_tail_000844f0(u32 value)
{
    (void)value;
    return gen_tailcallee_000844f0_000844d4(value);
}
