/* GT PSP EBOOT 0x001e2218 - leaf helper */
#include "b07_proj_r2_02.h"
void gen_b07_proj_r2_02_001e2218(Arg0Object_e1edc3 *value, s32 value2, Arg2Object_682b06 *object3)
{
  Frame_001e2218 frame;
  LocalView_b07_proj_r2_02_001e2218_tmp *object_ptr;
  u32 word;
  s32 *aux_ptr;
  aux_ptr = (void *) (&value->u32_190);
  thunk_FUN_15a5_00257ab8(&frame.slot_3c, gen_arrs32_004f2ed8);
  FUN_003304e0(gen_arru8_004f175c);
  if ((&frame.slot_3c) != aux_ptr)
  {
    FUN_00257ad8(&frame.slot_3c, value->u32_190);
  }
  thunk_FUN_15a5_00257ab8(&frame.slot_40, gen_arrs32_004f2ed8);
  if (aux_ptr != (&frame.slot_40))
  {
    FUN_00257ad8(aux_ptr, frame.slot_40);
  }
  FUN_4202_002579ec(&frame.slot_40);
  FUN_0033057c(gen_arru8_004f175c);
  if (frame.slot_3c == 0)
  {
    object_ptr = GT_LOAD_P(void, object3->voidptr_0);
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
    object_ptr = GT_LOAD_P(void, object3->voidptr_0);
  }
  if (object_ptr != 0)
  {
    thunk_FUN_6c6e_00165178(frame.slot_38, object3);
    object_ptr = GT_LOAD_P(LocalView_b07_proj_r2_02_001e2218_tmp, frame.slot_38[0]);
    if (GT_LOAD_P(LocalView_b07_proj_r2_02_001e2218_tmp, frame.slot_38[0]) == 0)
    {
      FUN_00257b7c(gen_str_004a3a08);
    }
    FUN_6c6e_001b66cc(object_ptr, ((void *) value) + 0xe8);
    object_ptr = GT_LOAD_P(LocalView_b07_proj_r2_02_001e2218_tmp, frame.slot_38[0]);
    if (GT_LOAD_P(LocalView_b07_proj_r2_02_001e2218_tmp, frame.slot_38[0]) == 0)
    {
      FUN_00257b7c(gen_str_004a3a08);
      word = 0x3c020000;
    }
    else
    {
      word = GT_LOAD_P(LocalView_b07_proj_r2_02_001e2218_tmp, frame.slot_38[0])->u32_e0;
    }
    object_ptr->u32_e0 = word & 0xffffbfff;
    if (value2 != 0)
    {
      if (GT_LOAD_P(LocalView_b07_proj_r2_02_001e2218_tmp, frame.slot_38[0]) == 0)
      {
        FUN_00257b7c(gen_str_004a3a08);
      }
      FUN_8cdc_001b6a60(GT_LOAD_P(LocalView_b07_proj_r2_02_001e2218_tmp, frame.slot_38[0]), value2);
    }
    FUN_002579ec(frame.slot_38);
  }
  FUN_003304e0(gen_arru8_004f175c);
  if (((void *) aux_ptr) != object3)
  {
    FUN_00257ad8(aux_ptr, object3->s32_0);
  }
  if (value2 != 0)
  {
    FUN_de2c_001a7114(value2, *aux_ptr);
  }
  FUN_0033057c(gen_arru8_004f175c);
  FUN_4202_002579ec(&frame.slot_3c);
  return;
}
