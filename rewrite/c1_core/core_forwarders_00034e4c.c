/* GT PSP EBOOT 0x00034e4c - non-tail call forward to 0x0012dd70 */
#include "c1_core.h"

extern u64 ext_0012dd70(void *, u32, u32, u32);

u64 core_forwarders_00034e4c(u32 a0, u32 a1, u32 a2, u32 a3)
{
    volatile u64 result = ext_0012dd70(gt_ptr_from_u32(a0), a1, a2, a3);
    return result;
}
