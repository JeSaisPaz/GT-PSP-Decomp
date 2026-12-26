/* GT PSP EBOOT 0x00041090 - true tail call to 0x00040ef0. */
#include "g2m_b01.h"

u32 gen_tail_00041090(void)
{
    return gen_tailcallee_00041090_00040ef0(GT_LOAD_P(void, gen_ptr_004dec70));
}
