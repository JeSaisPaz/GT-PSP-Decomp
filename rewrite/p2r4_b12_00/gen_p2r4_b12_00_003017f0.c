/* GT PSP EBOOT 0x003017f0 - leaf helper */
#include "p2r4_b12_00.h"
#include "../include/gt_fpu.h"
void gen_p2r4_b12_00_003017f0(float value_f, void *value2, s32 value3)
{
  u32 value = gt_fpu_bits(value_f);
  Frame_003017f0 frame;
  u64 result;
  frame.slot_30 = FUN_15ba_00441ea8(value3, value_f);
  frame.slot_48 = frame.slot_30;
  FUN_2d65_003b7ecc(frame.slot_40, (s32) frame.slot_30, ((u8 *) (&frame.slot_48)) + 4);
  FUN_104f_00442508(value2, frame.slot_40);
  result = FUN_3a4e_00441ea8(gt_fpu_from_bits(value), value3 + 0xc);
  frame.slot_4c = (u32) (((u64) result) >> 0x20);
  frame.slot_30 = result;
  FUN_56fb_003b7ecc(frame.slot_40, (s32) result, &frame.slot_4c);
  FUN_104f_00442508((void *) (((u8 *) value2) + 0xc), frame.slot_40);
  return;
}
