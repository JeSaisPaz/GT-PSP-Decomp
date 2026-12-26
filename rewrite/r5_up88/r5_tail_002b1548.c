/* GT PSP EBOOT 0x002b1548 - true tail call to 0x00433cc0. */
#include "r5_up88.h"

void *r5_tail_002b1548(void *source, float input)
{
    (void)source;
    (void)input;
    return r5_tailcallee_002b1548_00433cc0(source, gt_fpu_bits(input));
}
