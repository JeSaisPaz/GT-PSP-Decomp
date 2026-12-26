/* GT PSP EBOOT 0x00169650 - true tail call to 0x00168088. */
#include "g2m_b05.h"

void gen_tail_00169650(void)
{
    gen_tailcallee_00169650_00168088(GT_LOAD_P(void, gen_ptr_004efa78));
}
