/* GT PSP EBOOT 0x001d6d9c - leaf helper */
#include "p2r5_b07_00.h"
void p2r5_p2r5_b07_00_001d6d9c(float value_float, float value2_float, Arg2Object_c56dc9 *value3, s32 value4)
{
  u32 value = gt_fpu_bits(value_float);
  u32 value2 = gt_fpu_bits(value2_float);
  LocalView_p2r5_b07_00_001d6d9c_ptr *object_ptr;
  object_ptr = (LocalView_p2r5_b07_00_001d6d9c_ptr *) ((GT_LOAD_P(u8, *((GT_PTR32(u8) *) (((u8 *) (((void *) value3) + (((value3->s32_140 << 0x18) >> 0x1f) * (-0xc)))) + 0xec)))) + (value4 * 8));
  object_ptr->u32_4 = value2;
  object_ptr->u32_0 = value;
  return;
}
