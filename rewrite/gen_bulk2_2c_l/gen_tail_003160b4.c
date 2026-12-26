/* GT PSP EBOOT 0x003160b4 - true tail call to 0x00316088. */
#include "gen_bulk2_2c_l.h"

void gen_tail_003160b4(u32 value)
{
    gen_tailcallee_003160b4_00316088(*(u32 *) gt_ptr_from_u32(value));
}
