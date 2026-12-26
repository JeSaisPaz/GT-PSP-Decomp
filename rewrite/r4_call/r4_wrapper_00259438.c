/* GT PSP EBOOT 0x00259438 - straight-line wrapper with 1 call(s). */
#include "r4_call.h"

u32 r4_tgt_00257ab8(u32 a0, void * a1, void * a2, void * a3);

u32 r4_wrapper_00259438(u32 a0, void * a1, void * a2, void * a3)
{
    (void)a0;
    (void)a1;
    (void)a2;
    (void)a3;
    return r4_tgt_00257ab8(a0, r4_data_004f2ed8, a2, a3);
}
