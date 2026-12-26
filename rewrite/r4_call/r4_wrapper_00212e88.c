/* GT PSP EBOOT 0x00212e88 - straight-line wrapper with 1 call(s). */
#include "r4_call.h"

void r4_tgt_00162cf0(float x, float y, void *object);

void r4_wrapper_00212e88(float x, float y, void *unused, void *object)
{
    (void)unused;
    r4_tgt_00162cf0(x, y, object);
}
