/* GT PSP EBOOT 0x002358a4 - true tail call to 0x0023572c. */
#include "g2m_b08.h"

u32 gen_tail_002358a4(void)
{
    return gen_tailcallee_002358a4_0023572c(GT_LOAD_P(void, gen_ptr_004f2768));
}
