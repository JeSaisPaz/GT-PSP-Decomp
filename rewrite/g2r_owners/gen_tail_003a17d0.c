/* GT PSP EBOOT 0x003a17d0 - true tail call to 0x003a17d8. */
#include "g2r_owners.h"

u32 gen_tail_003a17d0(void *value)
{
    (void)value;
    return gen_tailcallee_003a17d0_003a17d8(((void *)value + -4));
}
