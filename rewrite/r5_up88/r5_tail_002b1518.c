/* GT PSP EBOOT 0x002b1518 - true tail call to 0x00433b5c. */
#include "r5_up88.h"

void *r5_tail_002b1518(void *source, u32 input)
{
    (void)source;
    (void)input;
    return r5_tailcallee_002b1518_00433b5c(source, input);
}
