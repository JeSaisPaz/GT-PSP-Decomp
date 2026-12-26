/* GT PSP EBOOT 0x0033c0f0 - leaf helper */
#include "p2_b12_01.h"
u64 gen_p2_b12_01_0033c0f0(Arg0Object_bc9956 *value, u32 value2, u32 value3)
{
  LocalView_p2_b12_01_0033c0f0_obj1 *clock = (LocalView_p2_b12_01_0033c0f0_obj1 *) GT_LOAD_P(void, value->voidptr_b0);
  u64 now = GT_LOAD_FN(Vcall_0033c0f0_1, GT_LOAD_P(Vtable_0033c0f0_obj1, clock->ptr_0)->ptr_1c)(clock, gt_ptr_from_u32(value2), gt_ptr_from_u32(value3));
  u32 *offset = (u32 *) (void *) (((u8 *) value) + 0x920);
  return now + (((u64) offset[1] << 32) | offset[0]);
}
