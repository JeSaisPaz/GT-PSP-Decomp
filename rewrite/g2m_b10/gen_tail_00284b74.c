/* GT PSP EBOOT 0x00284b74 - true tail call to 0x002849e4. */
#include "g2m_b10.h"

void gen_tail_00284b74(void)
{
    gen_tailcallee_00284b74_002849e4(GT_LOAD_P(void, gen_ptr_004fb558));
}
