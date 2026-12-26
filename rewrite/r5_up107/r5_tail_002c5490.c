/* GT PSP EBOOT 0x002c5490 - true tail call to 0x002d0f8c. */
#include "r5_up107.h"

void * r5_tail_002c5490(u32 source, u32 input)
{
    (void)source;
    (void)input;
    return r5_tailcallee_002c5490_002d0f8c(source, input);
}
