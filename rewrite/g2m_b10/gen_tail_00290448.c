/* GT PSP EBOOT 0x00290448 - true tail call to 0x00290338. */
#include "g2m_b10.h"

u32 gen_tail_00290448(void)
{
    return gen_tailcallee_00290448_00290338(GT_LOAD_P(void, gen_ptr_004fb648));
}
