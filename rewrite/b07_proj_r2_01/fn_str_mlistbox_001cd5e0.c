/* GT PSP EBOOT 0x001cd5e0 - leaf helper */
#include "b07_proj_r2_01.h"
void fn_str_mlistbox_001cd5e0(u8 *object, u32 value2, s32 value3, Arg3Object_38dc14 *object4)
{
  Frame_001cd5e0 frame;
  s32 word;
  LocalView_b07_proj_r2_01_001cd5e0_tmp2 *object_ptr;
  LocalView_b07_proj_r2_01_001cd5e0_ptr *item_ptr;
  u32 result;
  (void) value2;
  if (value3 == 0)
  {
    FUN_70d5_001c962c(frame.slot_2c, value2);
    if (GT_LOAD_P(LocalView_b07_proj_r2_01_001cd5e0_tmp2, frame.slot_2c[0]) == 0)
    {
      FUN_00257b7c(gen_str_004a29b8);
      result = 0xc11da50;
    }
    else
    {
      result = GT_LOAD_P(LocalView_b07_proj_r2_01_001cd5e0_tmp2, frame.slot_2c[0])->u32_138;
    }
    FUN_00283eec(&frame.slot_30, GenBitsF32(result));
    if (((void *) object) != (&frame.slot_30))
    {
      FUN_70d5_00257ad8(object, frame.slot_30);
    }
    FUN_002579ec(&frame.slot_30);
    FUN_002579ec(frame.slot_2c);
  }
  else
    if (value3 == 1)
  {
    FUN_70d5_001c962c(frame.slot_2c, value2);
    object_ptr = GT_LOAD_P(LocalView_b07_proj_r2_01_001cd5e0_tmp2, frame.slot_2c[0]);
    if (GT_LOAD_P(LocalView_b07_proj_r2_01_001cd5e0_tmp2, frame.slot_2c[0]) == 0)
    {
      FUN_00257b7c(gen_str_004a29b8);
      item_ptr = GT_LOAD_P(LocalView_b07_proj_r2_01_001cd5e0_ptr, object4->ptr_0);
    }
    else
    {
      item_ptr = GT_LOAD_P(LocalView_b07_proj_r2_01_001cd5e0_ptr, object4->ptr_0);
    }
    if (item_ptr == 0)
    {
      FUN_00257b7c(gen_str_004a297c);
      word = 0;
    }
    else
    {
      word = (s32) (__UINTPTR_TYPE__) GT_LOAD_P(Vtable_001cd5e0_ptr, item_ptr->ptr_0);
    }
    result = gt_fpu_bits(GT_LOAD_FN(Vcall_001cd5e0_1, GT_LOAD_P(Vtable_001cd5e0_ptr, item_ptr->ptr_0)->ptr_54)(item_ptr));
    object_ptr->u32_138 = result;
    if (GT_LOAD_P(LocalView_b07_proj_r2_01_001cd5e0_tmp2, frame.slot_2c[0]) == 0)
    {
      FUN_00257b7c(gen_str_004a29b8);
      item_ptr = GT_LOAD_P(LocalView_b07_proj_r2_01_001cd5e0_ptr, object4->ptr_0);
    }
    else
    {
      item_ptr = GT_LOAD_P(LocalView_b07_proj_r2_01_001cd5e0_ptr, object4->ptr_0);
    }
    if (item_ptr == 0)
    {
      FUN_00257b7c(gen_str_004a297c);
      object_ptr = 0;
    }
    else
    {
      object_ptr = (void *) GT_LOAD_P(Vtable_001cd5e0_ptr, item_ptr->ptr_0);
    }
    result = gt_fpu_bits(GT_LOAD_FN(Vcall_001cd5e0_1, GT_LOAD_P(Vtable_001cd5e0_ptr, item_ptr->ptr_0)->ptr_54)(item_ptr));
    GT_LOAD_P(LocalView_b07_proj_r2_01_001cd5e0_tmp2, frame.slot_2c[0])->u32_13c = result;
    FUN_002579ec(frame.slot_2c);
  }
  return;
}
