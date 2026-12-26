/* GT PSP EBOOT 0x000a866c - leaf helper */
#include "p3_alclean_02.h"
void p3al_p3_alclean_02_000a866c(float value_float, float value2_float, void *value3)
{
  u32 value = gt_fpu_bits(value_float);
  u32 value2 = gt_fpu_bits(value2_float);
  Frame_000a866c frame;
  void *aux_ptr;
  s32 offset;
  offset = 0;
  aux_ptr = value3 + 0x74;
  frame.slot_20 = value;
  frame.slot_1c = value2;
  FUN_50e3_00346c0c(value3 + 8, value3 + 8, &frame.slot_20);
  do
  {
    offset = offset + 1;
    FUN_50e3_00346c0c(aux_ptr, aux_ptr, &frame.slot_20);
    aux_ptr = ((u8 *) aux_ptr) + 0x44;
  }
  while (offset != 8);
  return;
}
