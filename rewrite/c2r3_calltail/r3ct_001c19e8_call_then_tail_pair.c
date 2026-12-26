/* GT PSP EBOOT 0x001c19e8 - call 0x00173adc with the class tag then forward to 0x001c193c. */
#include "c2r3_calltail.h"
u32 r3ct_001c19e8_call_then_tail_pair(R3HolderRef *self, R3HolderRef *argument)
{
    (void)fn_00173adc(self, tag_004f2ed8);
    return fn_001c193c(self, argument);
}
