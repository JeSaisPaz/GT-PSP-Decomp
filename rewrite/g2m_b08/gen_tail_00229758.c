/* GT PSP EBOOT 0x00229758 - true tail call to 0x00229610. */
#include "g2m_b08.h"

u32 gen_tail_00229758(void)
{
    return gen_tailcallee_00229758_00229610(GT_LOAD_P(void, gen_ptr_004f2624));
}
