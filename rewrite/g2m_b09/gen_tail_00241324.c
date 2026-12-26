/* GT PSP EBOOT 0x00241324 - true tail call to 0x00241188. */
#include "g2m_b09.h"

u32 gen_tail_00241324(void)
{
    return gen_tailcallee_00241324_00241188(GT_LOAD_P(void, gen_ptr_004f28b0));
}
