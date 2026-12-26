/* GT PSP EBOOT 0x0021ee08 - true tail call to 0x0021ecf0. */
#include "g3_missing.h"

void gen_tail_0021ee08(void *value, u32 value2, u32 value3, void *value4)
{
    (void)value;
    (void)value2;
    (void)value3;
    (void)value4;
    gen_tailcallee_0021ee08_0021ecf0(value, value2, value3, value4, gen_arru8_004a6ac0, 16u);
}
