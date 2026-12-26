/* GT PSP EBOOT 0x003e4e28 - leaf helper */
#include "g2m_b15.h"
#include "../include/gt_fpu.h"
void gen_g2m_b15_003e4e28(float value_f, u32 value2)
{
  u32 value = gt_fpu_bits(value_f);
  Frame_003e4e28 frame;
  frame.slot_20[0] = value;
  FUN_00162e24(value2, frame.slot_20, 0);
  return;
}
