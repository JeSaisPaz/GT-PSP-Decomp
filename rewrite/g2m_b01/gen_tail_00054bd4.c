/* GT PSP EBOOT 0x00054bd4 - true tail call to 0x00054ac4. */
#include "g2m_b01.h"

u32 gen_tail_00054bd4(void)
{
    return gen_tailcallee_00054bd4_00054ac4(GT_LOAD_P(void, gen_ptr_004ded3c));
}
