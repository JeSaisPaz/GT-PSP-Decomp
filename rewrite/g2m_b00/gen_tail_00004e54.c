/* GT PSP EBOOT 0x00004e54 - true tail call to 0x00004d54. */
#include "g2m_b00.h"

u32 gen_tail_00004e54(void)
{
    return gen_tailcallee_00004e54_00004d54(GT_LOAD_P(void, gen_ptr_004de8fc));
}
