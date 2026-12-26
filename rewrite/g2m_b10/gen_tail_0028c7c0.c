/* GT PSP EBOOT 0x0028c7c0 - true tail call to 0x0028c6f8. */
#include "g2m_b10.h"

void gen_tail_0028c7c0(void)
{
    gen_tailcallee_0028c7c0_0028c6f8(GT_LOAD_P(void, gen_ptr_004fb600));
}
