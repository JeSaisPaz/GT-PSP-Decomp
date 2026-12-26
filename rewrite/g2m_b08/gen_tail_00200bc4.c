/* GT PSP EBOOT 0x00200bc4 - true tail call to 0x00200860. */
#include "g2m_b08.h"

void gen_tail_00200bc4(void)
{
    gen_tailcallee_00200bc4_00200860(GT_LOAD_P(void, gen_ptr_004f1d8c));
}
