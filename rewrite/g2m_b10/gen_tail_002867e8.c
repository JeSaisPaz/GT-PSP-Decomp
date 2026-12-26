/* GT PSP EBOOT 0x002867e8 - true tail call to 0x00286720. */
#include "g2m_b10.h"

void gen_tail_002867e8(void)
{
    gen_tailcallee_002867e8_00286720(GT_LOAD_P(void, gen_ptr_004fb5ac));
}
