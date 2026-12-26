/* GT PSP EBOOT 0x001c9df8 - leaf helper */
#include "b07_proj_r2_00.h"
void gen_b07_proj_r2_00_001c9df8(Arg0Object_8c90bb *value, s32 value2, Arg2Object_682b06 *object3)
{
  Frame_001c9df8 frame;
  LocalView_b07_proj_r2_00_001c9df8_tmp *object_ptr;
  u32 word;
  LocalView_b07_proj_r2_00_001c9df8_ptr *item_ptr;
  item_ptr = (void *) (&value->u32_188);
  thunk_FUN_15a5_00257ab8(&frame.slot_3c, gen_arrs32_004f2ed8);
  FUN_003304e0(gen_arru8_004f1134);
  if (((void *) (&frame.slot_3c)) != item_ptr)
  {
    FUN_00257ad8(&frame.slot_3c, value->u32_188);
  }
  thunk_FUN_15a5_00257ab8(&frame.slot_40, gen_arrs32_004f2ed8);
  if (((void *) item_ptr) != (&frame.slot_40))
  {
    FUN_70d5_00257ad8(item_ptr, frame.slot_40);
  }
  FUN_4202_002579ec(&frame.slot_40);
  FUN_0033057c(gen_arru8_004f1134);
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
      FUN_00257b7c(gen_str_004a2984);
    }
    FUN_caf3_001b66cc(frame.slot_3c, 0);
    object_ptr = GT_LOAD_P(void, object3->voidptr_0);
  }
  if (object_ptr != 0)
  {
    thunk_FUN_6c6e_00165178(frame.slot_38, object3);
    object_ptr = GT_LOAD_P(LocalView_b07_proj_r2_00_001c9df8_tmp, frame.slot_38[0]);
    if (GT_LOAD_P(LocalView_b07_proj_r2_00_001c9df8_tmp, frame.slot_38[0]) == 0)
    {
      FUN_00257b7c(gen_str_004a2984);
    }
    FUN_6c6e_001b66cc(object_ptr, ((void *) value) + 0xe8);
    object_ptr = GT_LOAD_P(LocalView_b07_proj_r2_00_001c9df8_tmp, frame.slot_38[0]);
    if (GT_LOAD_P(LocalView_b07_proj_r2_00_001c9df8_tmp, frame.slot_38[0]) == 0)
    {
      FUN_00257b7c(gen_str_004a2984);
      word = 0x3c020000;
    }
    else
    {
      word = GT_LOAD_P(LocalView_b07_proj_r2_00_001c9df8_tmp, frame.slot_38[0])->u32_e0;
    }
    object_ptr->u32_e0 = word & 0xffffbfff;
    if (value2 != 0)
    {
      if (GT_LOAD_P(LocalView_b07_proj_r2_00_001c9df8_tmp, frame.slot_38[0]) == 0)
      {
        FUN_00257b7c(gen_str_004a2984);
      }
      FUN_8cdc_001b6a60(GT_LOAD_P(LocalView_b07_proj_r2_00_001c9df8_tmp, frame.slot_38[0]), value2);
    }
    FUN_002579ec(frame.slot_38);
  }
  FUN_003304e0(gen_arru8_004f1134);
  if (((void *) item_ptr) == object3)
  {
    object_ptr = GT_LOAD_P(LocalView_b07_proj_r2_00_001c9df8_tmp, item_ptr->ptr_0);
  }
  else
  {
    FUN_70d5_00257ad8(item_ptr, object3->s32_0);
    object_ptr = GT_LOAD_P(LocalView_b07_proj_r2_00_001c9df8_tmp, item_ptr->ptr_0);
  }
  FUN_001a7114(value2, object_ptr);
  FUN_0033057c(gen_arru8_004f1134);
  FUN_4202_002579ec(&frame.slot_3c);
  return;
}
