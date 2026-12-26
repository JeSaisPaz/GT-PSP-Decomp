/* GT PSP EBOOT 0x003739d8 - set a state marker word */
#include "r7_libc.h"

u32 libc_mark_state_003739d8(u32 unused, R7LibcWordPair *state)
{
    (void)unused;
    state->second = 0x2000u;
    return 0;
}
