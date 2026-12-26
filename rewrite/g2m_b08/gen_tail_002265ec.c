/* GT PSP EBOOT 0x002265ec - true tail call to 0x0022650c. */
#include "g2m_b08.h"

u32 gen_tail_002265ec(void)
{
    return gen_tailcallee_002265ec_0022650c(GT_LOAD_P(void, gen_ptr_004f2580));
}
