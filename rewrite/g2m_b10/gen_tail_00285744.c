/* GT PSP EBOOT 0x00285744 - true tail call to 0x0028564c. */
#include "g2m_b10.h"

u32 gen_tail_00285744(void)
{
    return gen_tailcallee_00285744_0028564c(GT_LOAD_P(void, gen_ptr_004fb574));
}
