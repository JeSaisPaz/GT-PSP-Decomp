/* GT PSP EBOOT 0x002563dc - true tail call to 0x002562fc. */
#include "g2m_b09.h"

u32 gen_tail_002563dc(void)
{
    return gen_tailcallee_002563dc_002562fc(GT_LOAD_P(void, gen_ptr_004f2eb4));
}
