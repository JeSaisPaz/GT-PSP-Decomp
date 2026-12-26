/* GT PSP EBOOT 0x000509c4 - leaf helper */
#include "p2r9s_b01_00.h"
u32 fn_str_mcarparameter_000509c4(u32 value, u32 value2, u32 value3, u32 value4)
{
  Frame_000509c4 frame;
  void *aux_ptr;
  void *temp_ptr;
  (void) value;
  (void) value2;
  (void) value3;
  FUN_000507c4(frame.slot_2c, gt_ptr_from_u32(value2));
  if (frame.slot_2c[0] == 0)
  {
    FUN_00257b7c(gen_str_0049a188);
  }
  aux_ptr = (void *) FUN_00050678(frame.slot_2c[0]);
  FUN_002579ec(frame.slot_2c);
  FUN_70d5_000507c4(&frame.slot_30, value4);
  if (frame.slot_30 == 0)
  {
    FUN_00257b7c(gen_str_0049a188);
  }
  temp_ptr = (void *) FUN_7699_00050678(frame.slot_30);
  FUN_002579ec(&frame.slot_30);
  return FUN_000a2c48(aux_ptr, temp_ptr);
}
