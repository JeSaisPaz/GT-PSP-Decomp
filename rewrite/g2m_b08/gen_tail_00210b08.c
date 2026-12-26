/* GT PSP EBOOT 0x00210b08 - true tail call to 0x00210980. */
#include "g2m_b08.h"

u32 gen_tail_00210b08(void)
{
    return gen_tailcallee_00210b08_00210980(GT_LOAD_P(void, gen_ptr_004f2230));
}
