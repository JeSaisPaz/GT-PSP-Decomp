/* GT PSP EBOOT 0x003b7144 - true tail call to 0x003b714c. */
#include "g2r_owners.h"

u32 gen_tail_003b7144(GenTailObj_003b7144 *value)
{
    (void)value;
    return gen_tailcallee_003b7144_003b714c(((void *)value + -24));
}
