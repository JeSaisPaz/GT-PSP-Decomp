/* GT PSP EBOOT 0x0005f094 - true tail call to 0x0005ec90. */
#include "gen_front_04.h"

void gen_tail_0005f094(GenTailObj_0005f094 *value)
{
    (void)value;
    gen_tailcallee_0005f094_0005ec90(value->f_0);
    return;
}
