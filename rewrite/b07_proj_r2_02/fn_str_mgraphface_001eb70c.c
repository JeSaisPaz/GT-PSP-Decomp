/* GT PSP EBOOT 0x001eb70c - leaf helper */
#include "b07_proj_r2_02.h"
void fn_str_mgraphface_001eb70c(u32 *object, u32 value2, s32 value3, Arg3Object_674a8d *object4)
{
  Frame_001eb70c frame;
  u32 result;
  s32 state;
  LocalView_b07_proj_r2_02_001eb70c_ptr *object_ptr;
  if (value3 < 1)
  {
    FUN_1eba_001ea140(&frame.slot_3c, value2);
    if (GT_LOAD_P(LocalView_b07_proj_r2_02_NestedView_001eb70c_1, frame.slot_3c) == 0)
    {
      FUN_00257b7c(gen_str_004a3eb4);
      result = 0;
    }
    else
    {
      result = GT_LOAD_P(LocalView_b07_proj_r2_02_NestedView_001eb70c_1, frame.slot_3c)->u32_22c;
    }
    result = FUN_adbf_0031c968(gen_arru32_004f1874, result);
    FUN_d690_00381eb8(&frame.slot_38, result, frame.slot_3e);
    FUN_002692d4(&frame.slot_34, &frame.slot_38);
    if (object != (&frame.slot_34))
    {
      FUN_70d5_00257ad8(object, frame.slot_34);
    }
    FUN_002579ec(&frame.slot_34);
    if (((GT_LOAD_P(u8, frame.slot_38) + (-0xc)) != gen_arru8_00570fd0) && ((state = FUN_0035c804(GT_LOAD_P(u8, frame.slot_38) + (-4), 0xffffffff), state < 1)))
    {
      FUN_0038142c(GT_LOAD_P(u8, frame.slot_38) + (-0xc), &frame.slot_40);
    }
    FUN_002579ec(&frame.slot_3c);
  }
  else
  {
    object_ptr = GT_LOAD_P(LocalView_b07_proj_r2_02_001eb70c_ptr, object4->ptr_0);
    if (object_ptr == 0)
    {
      FUN_00257b7c(gen_str_004a3e0c);
      state = 0;
    }
    else
    {
      state = (s32) (__UINTPTR_TYPE__) GT_LOAD_P(Vtable_001eb70c_ptr, object_ptr->ptr_0);
    }
    GT_LOAD_FN(Vcall_001eb70c_1, GT_LOAD_P(Vtable_001eb70c_ptr, object_ptr->ptr_0)->ptr_c)(frame.slot_2c, object_ptr);
    FUN_001ea140(&frame.slot_30, value2);
    if (GT_LOAD_P(LocalView_b07_proj_r2_02_NestedView_001eb70c_1, frame.slot_30) == 0)
    {
      FUN_6c6e_00257b7c(gen_str_004a3eb4, GT_LOAD_P(u8, frame.slot_2c[0]));
    }
    result = FUN_1533_0031ca54(gen_arru8_004f1874, GT_LOAD_P(u8, frame.slot_2c[0]), 0xffffffff);
    GT_LOAD_P(LocalView_b07_proj_r2_02_NestedView_001eb70c_1, frame.slot_30)->u32_22c = result;
    FUN_002579ec(&frame.slot_30);
    if (((GT_LOAD_P(u8, frame.slot_2c[0]) + (-0xc)) != gen_arru8_00570fd0) && ((state = FUN_0035c804(GT_LOAD_P(u8, frame.slot_2c[0]) + (-4), 0xffffffff), state < 1)))
    {
      FUN_0038142c(GT_LOAD_P(u8, frame.slot_2c[0]) + (-0xc), &frame.slot_3f);
    }
  }
  return;
}
