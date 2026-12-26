/* GT PSP EBOOT 0x003a4e50 - true tail call to 0x00084640. */
#include "g2m_b14.h"

void * gen_tail_003a4e50(void *value, GenTailObj_003a4e50 *value2, u32 value3)
{
    (void)value;
    (void)value2;
    (void)value3;
    return gen_tailcallee_003a4e50_00084640(value, ((void *)value2 + -8), value3);
}
