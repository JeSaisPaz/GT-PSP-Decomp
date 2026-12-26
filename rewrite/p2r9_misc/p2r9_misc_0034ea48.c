/* GT PSP EBOOT 0x0034ea48 - unconditional self-recursion; never returns */
#include "p2r9_misc.h"

void p2r9_misc_0034ea48(void)
{
    for (;;)
        __asm__ volatile("" ::: "memory");
}
