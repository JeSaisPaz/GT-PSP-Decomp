/* GT PSP EBOOT 0x000e1218 - non-tail call forward to 0x000e111c */
#include "c1_core.h"

extern u64 ext_000e111c(void *, u32, u32, u32);

u64 core_forwarders_000e1218(u32 a0, u32 a1, u32 a2, u32 a3)
{
    volatile u64 result = ext_000e111c(gt_ptr_from_u32(a0), a1, a2, a3);
    return result;
}
