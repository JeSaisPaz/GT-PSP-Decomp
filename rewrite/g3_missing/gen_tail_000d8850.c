/* GT PSP EBOOT 0x000d8850 - true tail call to 0x000d8804. */
#include "g3_missing.h"

void gen_tail_000d8850(u32 value, u32 value2, u32 value3, u32 value4, u32 value5, void *value6)
{
    (void)value;
    (void)value2;
    (void)value3;
    (void)value4;
    (void)value5;
    (void)value6;
    gen_tailcallee_000d8850_000d8804(value, value2, value3, value4, value5, value6);
    return;
}
