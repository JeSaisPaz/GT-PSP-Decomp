/* GT PSP EBOOT 0x002542c4 - true tail call to 0x00254118. */
#include "g2m_b09.h"

void gen_tail_002542c4(void)
{
    gen_tailcallee_002542c4_00254118(GT_LOAD_P(void, gen_ptr_004f2e24));
}
