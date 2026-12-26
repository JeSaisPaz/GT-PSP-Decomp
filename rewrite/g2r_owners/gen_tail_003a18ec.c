/* GT PSP EBOOT 0x003a18ec - true tail call to 0x003a18f4. */
#include "g2r_owners.h"

void gen_tail_003a18ec(void *value)
{
    (void)value;
    gen_tailcallee_003a18ec_003a18f4(((void *)value + -4));
    return;
}
