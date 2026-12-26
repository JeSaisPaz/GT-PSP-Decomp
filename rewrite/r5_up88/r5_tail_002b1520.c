/* GT PSP EBOOT 0x002b1520 - true tail call to 0x00433bb4. */
#include "r5_up88.h"

void *r5_tail_002b1520(void *source, u32 unused, u32 input, u32 target)
{
    (void)source;
    (void)input;
    (void)target;
    return r5_tailcallee_002b1520_00433bb4(source, unused, input, target);
}
