/* GT PSP EBOOT 0x001c2370 - leaf helper */
#include "b07_proj_r2_00.h"
void fn_str_projects_001c2370(u8 *value)
{
  Frame_001c2370 frame;
  s32 result;
  void *aux_ptr;
  void *temp_ptr;
  aux_ptr = FUN_00257c20(0x4d0, 4);
  FUN_001c0180(aux_ptr, value);
  GT_STORE_P(frame.slot_2c , aux_ptr);
  thunk_FUN_6c6e_00173ae4(&frame.slot_28, &frame.slot_2c);
  if (((void *) (value + 0x38)) != (&frame.slot_28))
  {
    FUN_70d5_00257ad8(value + 0x38, frame.slot_28);
  }
  FUN_002579ec(&frame.slot_28);
  FUN_00299d14(&frame.slot_30);
  if (frame.slot_30 == 0)
  {
    FUN_00257b7c(gen_str_004a2398);
  }
  temp_ptr = FUN_00297c30(frame.slot_30);
  thunk_FUN_a95f_00257a78(&frame.slot_24, temp_ptr);
  FUN_4202_002579ec(&frame.slot_30);
  result = frame.slot_24;
  if (frame.slot_24 == 0)
  {
    FUN_00257b7c(gen_str_004a2384);
  }
  FUN_00278be4(result, gen_str_004a23ac, value + 0x3c);
  if (frame.slot_24 == 0)
  {
    FUN_00257b7c(gen_str_004a2384);
  }
  FUN_00278be4(frame.slot_24, gen_str_004a23bc, value + 0x40);
  FUN_4202_002579ec(&frame.slot_24);
  return;
}
