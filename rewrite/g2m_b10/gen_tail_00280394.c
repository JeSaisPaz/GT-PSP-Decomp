/* GT PSP EBOOT 0x00280394 - true tail call to 0x002801f4. */
#include "g2m_b10.h"

void gen_tail_00280394(void)
{
    gen_tailcallee_00280394_002801f4(GT_LOAD_P(void, gen_ptr_004fb4c8));
}
