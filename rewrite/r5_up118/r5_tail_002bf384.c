/* GT PSP EBOOT 0x002bf384 - true tail call to 0x002bf28c. */
#include "r5_up118.h"

void r5_tail_002bf384(GenTailObj_002bf384 *source, float input)
{
    (void)source;
    r5_tailcallee_002bf384_002bf28c(input, source->f_0);
    return;
}
