/* GT PSP EBOOT 0x00259184 - true tail call to 0x002590bc. */
#include "g2m_b09.h"

void gen_tail_00259184(void)
{
    gen_tailcallee_00259184_002590bc(GT_LOAD_P(void, gen_ptr_004fb17c));
}
