/* GT PSP EBOOT 0x00208874 - true tail call to 0x00208794. */
#include "g2m_b08.h"

u32 gen_tail_00208874(void)
{
    return gen_tailcallee_00208874_00208794(GT_LOAD_P(void, gen_ptr_004f2010));
}
