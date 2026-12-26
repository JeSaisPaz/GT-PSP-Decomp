/* GT PSP EBOOT 0x002b1510 - true tail call to 0x00433b00. */
#include "r5_up88.h"

void *r5_tail_002b1510(void *source, u32 input)
{
    (void)source;
    (void)input;
    return r5_tailcallee_002b1510_00433b00(source, input);
}
