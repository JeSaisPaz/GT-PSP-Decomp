/* GT PSP EBOOT 0x00040174 - true tail call to 0x0003ff8c. */
#include "g2m_b01.h"

u32 gen_tail_00040174(void)
{
    return gen_tailcallee_00040174_0003ff8c(GT_LOAD_P(void, gen_ptr_004dec54));
}
