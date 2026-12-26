/* GT PSP EBOOT 0x00285f54 - true tail call to 0x003815e0. */
#include "r5_up34.h"

void * r5_tail_00285f54(void *value, void *value2)
{
    (void)value;
    (void)value2;
    return r5_tailcallee_00285f54_003815e0(((void *)value + 20), value2);
}
