/* GT PSP EBOOT 0x001e1e90 - leaf helper */
#include "b07_proj_r2_02.h"
void gen_b07_proj_r2_02_001e1e90(Arg0Object_5edaa4 *value, s32 value2, s32 *object3)
{
  Frame_001e1e90 frame;
  s32 state;
  s32 *aux_ptr;
  u32 word;
  aux_ptr = (void *) (&value->u32_15c);
  thunk_FUN_15a5_00257ab8(&frame.slot_3c, gen_arrs32_004f2ed8);
  word = value->u32_19c;
  FUN_003304e0(gen_arru8_004f175c);
  if ((&frame.slot_3c) != aux_ptr)
  {
    FUN_00257ad8(&frame.slot_3c, value->u32_15c);
  }
  value->u32_19c = 0xffffffff;
  thunk_FUN_15a5_00257ab8(&frame.slot_40, gen_arrs32_004f2ed8);
  if (aux_ptr != (&frame.slot_40))
  {
    FUN_00257ad8(aux_ptr, frame.slot_40);
  }
  FUN_4202_002579ec(&frame.slot_40);
  FUN_0033057c(gen_arru8_004f175c);
  if (frame.slot_3c == 0)
  {
    state = *object3;
  }
  else
  {
    if (value2 != 0)
    {
      FUN_fix223ba9_001b64d8(frame.slot_3c, value2);
    }
    if (frame.slot_3c == 0)
    {
      FUN_00257b7c(gen_str_004a3a08);
    }
    FUN_caf3_001b66cc(frame.slot_3c, 0);
    state = *object3;
  }
  if (state != 0)
  {
    thunk_FUN_e187_00165178(frame.slot_38, object3);
    state = frame.slot_38[0];
    if (frame.slot_38[0] == 0)
    {
      FUN_00257b7c(gen_str_004a3a08);
    }
    FUN_3d38_001b66cc(state, ((void *) value) + 0xe8);
    if (value2 != 0)
    {
      if (frame.slot_38[0] == 0)
      {
        FUN_00257b7c(gen_str_004a3a08);
      }
      FUN_001b6a60(frame.slot_38[0], value2);
    }
    FUN_4202_002579ec(frame.slot_38);
  }
  FUN_003304e0(gen_arru8_004f175c);
  if (aux_ptr != object3)
  {
    FUN_f599_00257ad8(aux_ptr, *object3);
  }
  value->u8_1dc = 1;
  value->u32_19c = word;
  FUN_0033057c(gen_arru8_004f175c);
  FUN_4202_002579ec(&frame.slot_3c);
  return;
}
