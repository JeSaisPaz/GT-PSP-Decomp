/* GT PSP EBOOT 0x001c1e4c - leaf helper */
#include "b07_proj_r2_00.h"
void fn_str_projects_001c1e4c(u8 *value)
{
  Frame_001c1e4c frame;
  s32 result;
  void *aux_ptr;
  FUN_00299d14(&frame.slot_2c);
  if (frame.slot_2c == 0)
  {
    FUN_00257b7c(gen_str_004a2398);
  }
  aux_ptr = FUN_00297c30(frame.slot_2c);
  thunk_FUN_a95f_00257a78(frame.slot_28, aux_ptr);
  FUN_4202_002579ec(&frame.slot_2c);
  result = frame.slot_28[0];
  if (frame.slot_28[0] == 0)
  {
    FUN_00257b7c(gen_str_004a2384);
  }
  FUN_00265b3c(frame.slot_30, gen_str_004a23ac);
  FUN_3d38_00279e18(result, frame.slot_30);
  FUN_00265d68(frame.slot_30);
  if (frame.slot_28[0] == 0)
  {
    FUN_00257b7c(gen_str_004a2384);
  }
  FUN_00265b3c(frame.slot_34, gen_str_004a23bc);
  FUN_3d38_00279e18(frame.slot_28[0], frame.slot_34);
  FUN_00265d68(frame.slot_34);
  thunk_FUN_d970_00257ab8(&frame.slot_38, gen_arrs32_004f2ed8);
  if (((void *) (value + 0x3c)) != (&frame.slot_38))
  {
    FUN_70d5_00257ad8(value + 0x3c, frame.slot_38);
  }
  FUN_002579ec(&frame.slot_38);
  thunk_FUN_d970_00257ab8(&frame.slot_3c, gen_arrs32_004f2ed8);
  if (((void *) (value + 0x40)) != (&frame.slot_3c))
  {
    FUN_70d5_00257ad8(value + 0x40, frame.slot_3c);
  }
  FUN_002579ec(&frame.slot_3c);
  thunk_FUN_d970_00257ab8(&frame.slot_40, gen_arrs32_004f2ed8);
  if (((void *) (value + 0x38)) != (&frame.slot_40))
  {
    FUN_70d5_00257ad8(value + 0x38, frame.slot_40);
  }
  FUN_002579ec(&frame.slot_40);
  thunk_FUN_00277e84();
  FUN_4202_002579ec(frame.slot_28);
  return;
}
