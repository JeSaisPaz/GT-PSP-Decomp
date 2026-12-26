/* GT PSP EBOOT 0x0023c640 - true tail call to 0x0023c524. */
#include "g2m_b08.h"

u32 gen_tail_0023c640(void)
{
    return gen_tailcallee_0023c640_0023c524(GT_LOAD_P(void, gen_ptr_004f2810));
}
