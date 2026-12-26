/* GT PSP EBOOT 0x002b1500 - true tail call to 0x00433ad4. */
#include "r5_up88.h"

void *r5_tail_002b1500(void *source, u32 input)
{
    (void)source;
    (void)input;
    return r5_tailcallee_002b1500_00433ad4(source, input);
}
