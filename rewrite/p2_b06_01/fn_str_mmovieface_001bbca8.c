/* GT PSP EBOOT 0x001bbca8 - leaf helper */
#include "p2_b06_01.h"
void fn_str_mmovieface_001bbca8(u32 value, u32 value2, s32 value3, u32 value4)
{
  Frame_001bbca8 frame;
  void *aux_ptr;
  (void) value;
  (void) value2;
  if (0 < value3)
  {
    FUN_1eba_001bae4c(&frame.slot_20, gt_ptr_from_u32(value2));
    FUN_001bae4c(frame.slot_1c, value4);
    if (frame.slot_20 == 0)
    {
      FUN_00257b7c(gen_str_004a1eb4);
    }
    if (frame.slot_1c[0] == 0)
    {
      FUN_00257b7c(gen_str_004a1eb4);
    }
    aux_ptr = FUN_001bb170(frame.slot_1c[0]);
    FUN_001bbc50(frame.slot_20, aux_ptr);
    FUN_4202_002579ec(frame.slot_1c);
    FUN_4202_002579ec(&frame.slot_20);
  }
  return;
}
