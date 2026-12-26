/* GT PSP EBOOT 0x002702ec - true tail call to 0x0027014c. */
#include "g2m_b09.h"

void gen_tail_002702ec(void)
{
    gen_tailcallee_002702ec_0027014c(GT_LOAD_P(void, gen_ptr_004fb3d8));
}
