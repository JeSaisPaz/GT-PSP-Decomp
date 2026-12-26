/* GT PSP EBOOT 0x0021f10c - true tail call to 0x0021ee38. */
#include "g2m_b08.h"

u32 gen_tail_0021f10c(void)
{
    return gen_tailcallee_0021f10c_0021ee38(GT_LOAD_P(void, gen_ptr_004f24bc));
}
