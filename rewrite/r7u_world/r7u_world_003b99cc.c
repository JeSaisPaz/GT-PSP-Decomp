/* GT PSP EBOOT 0x003b99cc - leaf helper */
#include "r7u_world.h"

void *r7u_world_003b99cc(s32 value, void *object2, u32 value3, u32 value4, u32 value5, u32 value6, float fvalue7, float fvalue8)
{
  return gt_ptr_from_u32(r7u_callee_000f8214(value + (-0xc), object2, value3, value4, value5, value6, fvalue7, fvalue8));
}
