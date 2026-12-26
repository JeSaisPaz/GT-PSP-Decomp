/* GT PSP EBOOT 0x00173318 - true tail call to 0x00324c44. */
#include "b05_ui_01.h"

void gen_tail_00173318(GenTailObj_00173318 *value)
{
    (void)value;
    gen_tailcallee_00173318_00324c44(((void *)value + 72));
    return;
}
