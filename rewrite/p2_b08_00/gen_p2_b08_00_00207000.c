/* GT PSP EBOOT 0x00207000 - leaf helper */
#include "p2_b08_00.h"
u32 gen_p2_b08_00_00207000(float value_float, u32 value2)
{
  u32 value = gt_fpu_bits(value_float);
  Frame_00207000 frame;
  FUN_00206d9c(value2, frame.slot_30, &frame.slot_2c, frame.slot_28);
  return FUN_00206f00(gt_fpu_from_bits(value), gt_fpu_from_bits(frame.slot_2c), gt_fpu_from_bits(frame.slot_28[0]), value2);
}
