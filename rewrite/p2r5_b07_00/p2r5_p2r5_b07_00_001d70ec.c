/* GT PSP EBOOT 0x001d70ec - leaf helper */
#include "p2r5_b07_00.h"
void p2r5_p2r5_b07_00_001d70ec(float value_float, float value2_float, float value3_float, float value4_float, Arg4Object_c56dc9 *value5, s32 value6)
{
  u32 value = gt_fpu_bits(value_float);
  u32 value2 = gt_fpu_bits(value2_float);
  u32 value3 = gt_fpu_bits(value3_float);
  u32 value4 = gt_fpu_bits(value4_float);
  LocalView_p2r5_b07_00_001d70ec_ptr *object_ptr;
  object_ptr = (LocalView_p2r5_b07_00_001d70ec_ptr *) ((GT_LOAD_P(u8, *((GT_PTR32(u8) *) (((u8 *) (((void *) value5) + (((value5->s32_140 << 0x17) >> 0x1f) * (-0xc)))) + 0x104)))) + (value6 * 8));
  object_ptr->u32_4 = value2;
  object_ptr->u32_0 = value;
  object_ptr = (LocalView_p2r5_b07_00_001d70ec_ptr *) ((GT_LOAD_P(u8, *((GT_PTR32(u8) *) (((u8 *) (((void *) value5) + (((value5->s32_140 << 0x17) >> 0x1f) * (-0xc)))) + 0x104)))) + ((value6 + 1) * 8));
  object_ptr->u32_4 = value4;
  object_ptr->u32_0 = value3;
  return;
}
