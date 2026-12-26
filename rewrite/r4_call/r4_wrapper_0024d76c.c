/* GT PSP EBOOT 0x0024d76c - straight-line wrapper with 2 call(s). */
#include "r4_call.h"

void r4_tgt_0024d59c(u32 a0, void * a1, void * a2, void * a3);
void r4_tgt_0032a924(void);

void r4_wrapper_0024d76c(u32 a0, void * a1, void * a2, void * a3)
{
    (void)a0;
    (void)a1;
    (void)a2;
    (void)a3;
    r4_tgt_0032a924();
    r4_tgt_0024d59c(a0, a1, a2, a3);
    return;
}
