/* GT PSP EBOOT 0x0027e588 - true tail call to 0x0027e3e4. */
#include "g2m_b09.h"

u32 gen_tail_0027e588(void)
{
    return gen_tailcallee_0027e588_0027e3e4(GT_LOAD_P(void, gen_ptr_004fb4ac));
}
