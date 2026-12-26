/* GT PSP EBOOT 0x00313f20 - jump thunk to 0x00448adc. */
#include "c2_thunks.h"

void c2_thunk_00313f20(void)
{
    c2_thunk_target_00448adc();
    return;
}
