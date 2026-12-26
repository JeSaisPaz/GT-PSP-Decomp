/* GT PSP EBOOT 0x00076cc0 - true tail call to 0x00076ae4. */
#include "gen_front_06.h"

void gen_tail_00076cc0(GenTailObj_00076cc0 *value, u32 value2, u32 value3)
{
    (void)value;
    (void)value2;
    (void)value3;
    gen_tailcallee_00076cc0_00076ae4(value->f_4, value2, value3);
    return;
}
