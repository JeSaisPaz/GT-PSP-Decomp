/* GT PSP EBOOT 0x00277cc8 - true tail call to 0x0026623c. */
#include "r5_up47.h"

void * r5_tail_00277cc8(void *value, void *value2)
{
    (void)value;
    (void)value2;
    return r5_tailcallee_00277cc8_0026623c(((void *)value + 24), value2);
}
