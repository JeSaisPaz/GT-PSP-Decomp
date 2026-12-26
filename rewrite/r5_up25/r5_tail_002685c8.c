/* GT PSP EBOOT 0x002685c8 - true tail call to 0x003815e0. */
#include "r5_up25.h"

void * r5_tail_002685c8(void *source, void *input)
{
    (void)source;
    (void)input;
    return r5_tailcallee_002685c8_003815e0((source + 20), input);
}
