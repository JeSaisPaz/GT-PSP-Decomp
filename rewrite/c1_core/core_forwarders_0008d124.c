/* GT PSP EBOOT 0x0008d124 - non-tail call forward to 0x0008bc28 */
#include "c1_core.h"

extern u64 ext_0008bc28(void *, u32, u32, u32);

u64 core_forwarders_0008d124(u32 a0, u32 a1, u32 a2, u32 a3)
{
    volatile u64 result = ext_0008bc28(gt_ptr_from_u32(a0), a1, a2, a3);
    return result;
}
