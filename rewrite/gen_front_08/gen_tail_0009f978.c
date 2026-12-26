/* GT PSP EBOOT 0x0009f978 - true tail call to 0x000a4420. */
#include "gen_front_08.h"

void gen_tail_0009f978(GenTailObj_0009f978 *value)
{
    (void)value;
    gen_tailcallee_0009f978_000a4420(((void *)value + 792));
    return;
}
