/* GT PSP EBOOT 0x00234a20 - true tail call to 0x002348ac. */
#include "g2m_b08.h"

u32 gen_tail_00234a20(void)
{
    return gen_tailcallee_00234a20_002348ac(GT_LOAD_P(void, gen_ptr_004f2748));
}
