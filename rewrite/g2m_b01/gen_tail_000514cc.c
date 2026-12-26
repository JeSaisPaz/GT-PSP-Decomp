/* GT PSP EBOOT 0x000514cc - true tail call to 0x00050eb4. */
#include "g2m_b01.h"

u32 gen_tail_000514cc(void)
{
    return gen_tailcallee_000514cc_00050eb4(GT_LOAD_P(void, gen_ptr_004ded20));
}
