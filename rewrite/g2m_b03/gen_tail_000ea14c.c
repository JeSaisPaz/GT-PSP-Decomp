/* GT PSP EBOOT 0x000ea14c - true tail call to 0x000ea010. */
#include "g2m_b03.h"

void gen_tail_000ea14c(void *value)
{
    (void)value;
    gen_tailcallee_000ea14c_000ea010(value);
    return;
}
