/* GT PSP EBOOT 0x003333a8 - leaf helper */
#include "p2_b12_01.h"
s32 gen_p2_b12_01_003333a8(Arg0Object_79925a *value, u32 value2, s32 value3)
{
  FUN_2d65_00375a88(gt_ptr_from_u32((u32) value->s32_20), value2, value3);
  value->s32_20 = value->s32_20 + value3;
  return value3;
}
