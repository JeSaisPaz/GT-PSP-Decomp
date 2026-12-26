/* GT PSP EBOOT 0x00254634 - leaf helper */
#include "p2r9g_b09_00.h"
void *p2r9g_p2r9g_b09_00_00254634(Arg0Object_64c8ff *value, void *value2)
{
  Frame_00254634 frame;
  u32 result;
  void *aux_ptr;
  void *temp_ptr;
  s32 word;
  LocalView_p2r9g_b09_00_00254634_ptr *object_ptr;
  u32 call_result;
  object_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b09_00_00254634_ptr, value->ptr_14);
  if (object_ptr == 0)
  {
    FUN_00257b7c(gen_str_004ab798);
  }
  result = GT_LOAD_FN(Vcall_00254634_1, GT_LOAD_P(Vtable_00254634_ptr, object_ptr->ptr_0)->ptr_120)(object_ptr);
  aux_ptr = (void *) FUN_00257c20(0x18, 4);
  FUN_00252018(aux_ptr, 0, result, 0, 0);
  GT_STORE_P(frame.slot_30 , (void *) aux_ptr);
  FUN_6c6e_00257ab8(frame.slot_2c, &frame.slot_30);
  if (((void *) (&value->ptr_18)) != frame.slot_2c)
  {
    FUN_8cdc_00257ad8(&value->ptr_18, frame.slot_2c[0]);
  }
  FUN_002579ec(frame.slot_2c);
  temp_ptr = (void *) GT_LOAD_P(void, value->voidptr_1c);
  if (value->s32_1c == 0)
  {
    if (GT_LOAD_P(LocalView_p2r9g_b09_00_NestedView_00254634_1, value->ptr_18) == 0)
    {
      FUN_00257b7c(gen_str_004ab7a0);
      temp_ptr = 0;
    }
    else
    {
      temp_ptr = (void *) GT_LOAD_P(void, GT_LOAD_P(LocalView_p2r9g_b09_00_NestedView_00254634_1, value->ptr_18)->voidptr_c);
    }
  }
  object_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b09_00_00254634_ptr, value->ptr_14);
  if (object_ptr == 0)
  {
    FUN_00257b7c(gen_str_004ab798);
    word = 0;
  }
  else
  {
    (void) word;
  }
  call_result = GT_LOAD_FN(Vcall_00254634_1, GT_LOAD_P(Vtable_00254634_ptr, object_ptr->ptr_0)->ptr_120)(object_ptr);
  FUN_32b2_00375a88(temp_ptr, value2, call_result);
  object_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b09_00_00254634_ptr, value->ptr_14);
  if (object_ptr == 0)
  {
    FUN_00257b7c(gen_str_004ab798);
    temp_ptr = 0;
  }
  else
  {
    (void) temp_ptr;
  }
  temp_ptr = (void *) ((__INTPTR_TYPE__) GT_LOAD_FN(Vcall_00254634_1, GT_LOAD_P(Vtable_00254634_ptr, object_ptr->ptr_0)->ptr_120)(object_ptr));
  return gt_ptr_from_u32(gt_u32_from_ptr((u8 *) value2) + (((u32) ((__UINTPTR_TYPE__) ((void *) (((u8 *) temp_ptr) + 0xfU)))) & 0xfffffff0));
}
