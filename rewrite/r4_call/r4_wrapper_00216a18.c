/* GT PSP EBOOT 0x00216a18 - straight-line wrapper with 1 call(s). */
#include "r4_call.h"

void r4_tgt_00249300(u32 a0, void * a1, void * a2, void * a3);

void r4_wrapper_00216a18(void * a0, void * a1, void * a2, void * a3)
{
    (void)a0;
    (void)a1;
    (void)a2;
    (void)a3;
    r4_tgt_00249300(r4_word_004f28e8, a1, a2, a3);
    return;
}
