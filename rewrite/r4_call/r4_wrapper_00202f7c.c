/* GT PSP EBOOT 0x00202f7c - straight-line wrapper with 2 call(s). */
#include "r4_call.h"

u32 r4_tgt_001f7570(u32 a0, void * a1, void * a2, void * a3);
void r4_tgt_00202ed8(u32 a0, void * a1, void * a2, void * a3);

void r4_wrapper_00202f7c(u32 a0, void * a1, void * a2, void * a3)
{
    (void)a0;
    (void)a1;
    (void)a2;
    (void)a3;
    volatile u32 t1;
    t1 = r4_tgt_001f7570(a0 + 0x10c, a1, a2, a3);
    (void)t1;
    r4_tgt_00202ed8(a0, a1, a2, a3);
    return;
}
