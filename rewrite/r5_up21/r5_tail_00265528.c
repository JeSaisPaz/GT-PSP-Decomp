/* GT PSP EBOOT 0x00265528 - true tail call to 0x00257c54. */
#include "r5_up21.h"

u32 r5_tail_00265528(u32 source, u32 input)
{
    (void)source;
    (void)input;
    return r5_tailcallee_00265528_00257c54(source, input, 4u);
}
