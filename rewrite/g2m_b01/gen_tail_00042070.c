/* GT PSP EBOOT 0x00042070 - true tail call to 0x00041f08. */
#include "g2m_b01.h"

u32 gen_tail_00042070(void)
{
    return gen_tailcallee_00042070_00041f08(GT_LOAD_P(void, gen_ptr_004dec8c));
}
