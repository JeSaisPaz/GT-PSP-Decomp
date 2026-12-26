/* GT PSP EBOOT 0x0021734c - straight-line wrapper with 2 call(s). */
#include "r4_call.h"

u32 r4_tgt_002c6948(void * a0, void * a1, void * a2, void * a3);
void r4_tgt_002c70d8(void *source_object);

u32 r4_wrapper_0021734c(void * a0, void * a1, void * a2, void * a3)
{
    (void)a0;
    (void)a1;
    (void)a2;
    (void)a3;
    r4_tgt_002c70d8(a0);
    ((R4CallW8 *)(a0))->f_8 = 0;
    return r4_tgt_002c6948((u8 *)a0 + 8, a1, a2, a3);
}
