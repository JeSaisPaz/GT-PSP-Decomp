/* GT PSP EBOOT 0x0020d700 - true tail call to 0x0020d180. */
#include "g2m_b08.h"

void gen_tail_0020d700(void)
{
    gen_tailcallee_0020d700_0020d180(GT_LOAD_P(void, gen_ptr_004f2140));
}
