/* GT PSP EBOOT 0x0046f718 - leaf helper */
#include "r8u_t27.h"

s32 r8u_t27_0046f718(void *object1, u32 value2, u32 value3)
{
  u32 text = *((u32 *) gt_ptr_from_u32(value2));
  return gen_callee_0046f5d0(object1, (s32) text, (s32) value3, *((s32 *) gt_ptr_from_u32(text - 0xc)));
}
