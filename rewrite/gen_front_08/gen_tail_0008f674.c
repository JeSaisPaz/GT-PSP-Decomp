/* GT PSP EBOOT 0x0008f674 - true tail call to 0x0008f250. */
#include "gen_front_08.h"

u32 gen_tail_0008f674(GenTailObj_0008f674 *value)
{
    (void)value;
    return gen_tailcallee_0008f674_0008f250(value->f_0);
}
