/* GT PSP EBOOT 0x0000056c - tail-call the helper with (0, 0xffff) and the remaining arguments. */
#include "r1_core.h"

void fn_str_gt5m_np_passp_callee(u32 a0, u32 a1, u32 a2, u32 a3)
{
    (void)a0;
    (void)a1;
    core_tail_0000051c(0u, 0xffffu, a2, a3);
}
