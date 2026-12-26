/* GT PSP EBOOT 0x0018ef5c - true tail call to 0x0018ee7c. */
#include "g2m_b06.h"

u32 gen_tail_0018ef5c(void)
{
    return gen_tailcallee_0018ef5c_0018ee7c(GT_LOAD_P(void, gen_ptr_004f03c8));
}
