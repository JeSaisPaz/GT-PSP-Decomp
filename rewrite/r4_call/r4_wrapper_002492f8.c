/* GT PSP EBOOT 0x002492f8 - straight-line wrapper with 1 call(s). */
#include "r4_call.h"

void r4_tgt_0024c3c8(u32 a0, void * a1, void * a2, void * a3);

void r4_wrapper_002492f8(void * a0, void * a1, void * a2, void * a3)
{
    (void)a0;
    (void)a1;
    (void)a2;
    (void)a3;
    r4_tgt_0024c3c8(((R4CallW78 *)(a0))->f_78, a1, a2, a3);
    return;
}
