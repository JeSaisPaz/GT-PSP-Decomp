/* GT PSP EBOOT 0x00208f74 - true tail call to 0x00208da4. */
#include "g2m_b08.h"

void gen_tail_00208f74(void)
{
    gen_tailcallee_00208f74_00208da4(GT_LOAD_P(void, gen_ptr_004f202c));
}
