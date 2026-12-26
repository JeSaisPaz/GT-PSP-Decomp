/* GT PSP EBOOT 0x0022ed08 - true tail call to 0x0022ebf4. */
#include "g2m_b08.h"

u32 gen_tail_0022ed08(void)
{
    return gen_tailcallee_0022ed08_0022ebf4(GT_LOAD_P(void, gen_ptr_004f26a0));
}
