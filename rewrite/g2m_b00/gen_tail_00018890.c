/* GT PSP EBOOT 0x00018890 - true tail call to 0x000183e8. */
#include "g2m_b00.h"

u32 gen_tail_00018890(void)
{
    return gen_tailcallee_00018890_000183e8(GT_LOAD_P(void, gen_ptr_004deac0));
}
