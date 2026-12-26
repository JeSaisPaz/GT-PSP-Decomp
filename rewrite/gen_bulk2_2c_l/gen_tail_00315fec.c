/* GT PSP EBOOT 0x00315fec - true tail call to 0x00315fb0. */
#include "gen_bulk2_2c_l.h"

void gen_tail_00315fec(u32 value)
{
    gen_tailcallee_00315fec_00315fb0(*(u32 *) gt_ptr_from_u32(value));
}
