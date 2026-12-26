/* GT PSP EBOOT 0x002bec8c - true tail call to 0x002bd060. */
#include "r5_up117.h"

void r5_tail_002bec8c(u32 source, u32 input, u32 target, u32 payload)
{
    (void)source;
    (void)input;
    (void)target;
    (void)payload;
    r5_tailcallee_002bec8c_002bd060(source, input, target, payload, 0u);
    return;
}
