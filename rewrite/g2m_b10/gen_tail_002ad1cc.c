/* GT PSP EBOOT 0x002ad1cc - true tail call to 0x002ad02c. */
#include "g2m_b10.h"

void gen_tail_002ad1cc(void)
{
    gen_tailcallee_002ad1cc_002ad02c(GT_LOAD_P(void, gen_ptr_004fb8b4));
}
