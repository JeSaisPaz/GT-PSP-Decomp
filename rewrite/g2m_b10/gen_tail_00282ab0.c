/* GT PSP EBOOT 0x00282ab0 - true tail call to 0x00282910. */
#include "g2m_b10.h"

void gen_tail_00282ab0(void)
{
    gen_tailcallee_00282ab0_00282910(GT_LOAD_P(void, gen_ptr_004fb51c));
}
