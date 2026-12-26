/* GT PSP EBOOT 0x001ba7e4 - true tail call to 0x001ba4bc. */
#include "g2m_b06.h"

void gen_tail_001ba7e4(void)
{
    gen_tailcallee_001ba7e4_001ba4bc(GT_LOAD_P(void, gen_ptr_004f0ce4));
}
