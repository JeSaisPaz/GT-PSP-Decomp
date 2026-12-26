/* GT PSP EBOOT 0x00123bc8 - non-tail call forward to 0x0011c74c */
#include "c1_core.h"

extern u64 ext_0011c74c(void *, u32, u32, u32);

u64 core_forwarders_00123bc8(u32 a0, u32 a1, u32 a2, u32 a3)
{
    volatile u64 result = ext_0011c74c(gt_ptr_from_u32(a0), a1, a2, a3);
    return result;
}
