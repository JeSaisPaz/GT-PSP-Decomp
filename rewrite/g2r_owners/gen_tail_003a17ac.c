/* GT PSP EBOOT 0x003a17ac - true tail call to 0x003a17b4. */
#include "g2r_owners.h"

void gen_tail_003a17ac(void *value)
{
    (void)value;
    gen_tailcallee_003a17ac_003a17b4(((void *)value + -4));
    return;
}
