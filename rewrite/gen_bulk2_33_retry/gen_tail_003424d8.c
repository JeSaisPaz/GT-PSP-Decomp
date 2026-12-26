/* GT PSP EBOOT 0x003424d8 - true tail call to 0x0033057c. */
#include "gen_bulk2_33_retry.h"

u32 gen_tail_003424d8(GenTailObj_003424d8 *value)
{
    return gen_tailcallee_003424d8_0033057c(value->mutex_48);
}
