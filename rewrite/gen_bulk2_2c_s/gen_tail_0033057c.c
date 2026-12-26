/* GT PSP EBOOT 0x0033057c - unlock the lightweight mutex once (tail call to 0x00476898). */
#include "gen_bulk2_2c_s.h"

u32 gen_tail_0033057c(void *mutex)
{
    return gen_tailcallee_0033057c_00476898(mutex, 1);
}
