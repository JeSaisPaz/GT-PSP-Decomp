/* GT PSP EBOOT 0x002cc018 - true tail call to 0x002bc030. */
#include "r5_up112.h"

u32 r5_tail_002cc018(void *source)
{
    /* delay slot of j 0x2bc030: sw zero,0x60(a0) */
    *(u32 *) (((void *) source) + 0x60) = 0;
    return r5_tailcallee_002cc018_002bc030(source);
}
