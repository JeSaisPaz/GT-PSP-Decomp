/* GT PSP EBOOT 0x000e7954 - true tail call to 0x000e7868. */
#include "g2m_b03.h"

void gen_tail_000e7954(void *value, void *value2)
{
    (void)value;
    (void)value2;
    gen_tailcallee_000e7954_000e7868(value2, value);
}
