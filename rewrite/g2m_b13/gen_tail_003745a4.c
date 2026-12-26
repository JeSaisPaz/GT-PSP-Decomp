/* GT PSP EBOOT 0x003745a4 - true tail call to 0x003754f4. */
#include "g2m_b13.h"

u32 gen_tail_003745a4(void *value)
{
    (void)value;
    return gen_tailcallee_003745a4_003754f4(value, (void *) gen_func_0037407c);
}
