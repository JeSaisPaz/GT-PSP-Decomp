/* GT PSP EBOOT 0x001d810c - leaf helper */
#include "b07_proj_r2_01.h"
u32 fn_str_mimageshape_001d810c(u32 *object, u32 value2, s32 value3, Arg3Object_17298a *object4)
{
  Frame_001d810c frame;
  s32 state;
  u32 result;
  LocalView_b07_proj_r2_01_001d810c_ptr *object_ptr;
  (void) value2;
  FUN_001d73b4(&frame.slot_44, gt_ptr_from_u32(value2));
  if (value3 == 0)
  {
    FUN_0031c920(frame.slot_34, gen_arru8_004daab8);
    if (GT_LOAD_P(LocalView_b07_proj_r2_01_NestedView_001d810c_1, frame.slot_44) == 0)
    {
      FUN_00257b7c(gen_str_004a352c);
      result = 0x24590000;
    }
    else
    {
      result = GT_LOAD_P(LocalView_b07_proj_r2_01_NestedView_001d810c_1, frame.slot_44)->u32_e8;
    }
    state = FUN_0031c968(frame.slot_34, result);
    if (state != 0)
    {
      FUN_d690_00381eb8(&frame.slot_4c, state, frame.slot_4e);
      FUN_002692d4(&frame.slot_48, &frame.slot_4c);
      if (object != (&frame.slot_48))
      {
        FUN_70d5_00257ad8(object, frame.slot_48);
      }
      FUN_002579ec(&frame.slot_48);
      if (((GT_LOAD_P(u8, frame.slot_4c) + (-0xc)) != gen_arru8_00570fd0) && ((state = FUN_0035c804(GT_LOAD_P(u8, frame.slot_4c) + (-4), 0xffffffff), state < 1)))
      {
        FUN_0038142c(GT_LOAD_P(u8, frame.slot_4c) + (-0xc), &frame.slot_4f);
      }
    }
  }
  else
    if (value3 == 1)
  {
    object_ptr = GT_LOAD_P(LocalView_b07_proj_r2_01_001d810c_ptr, object4->ptr_0);
    if (object_ptr == 0)
    {
      FUN_00257b7c(gen_str_004a34f8);
      state = 0;
    }
    else
    {
      state = (s32) (__UINTPTR_TYPE__) GT_LOAD_P(Vtable_001d810c_ptr, object_ptr->ptr_0);
    }
    GT_LOAD_FN(Vcall_001d810c_1, GT_LOAD_P(Vtable_001d810c_ptr, object_ptr->ptr_0)->ptr_c)(&frame.slot_40, object_ptr);
    if (GT_LOAD_P(LocalView_b07_proj_r2_01_NestedView_001d810c_1, frame.slot_44) == 0)
    {
      FUN_00257b7c(gen_str_004a352c);
    }
    FUN_0031c920(frame.slot_3c, gen_arru8_004daab8);
    result = FUN_1533_0031ca54(frame.slot_3c, GT_LOAD_P(u8, frame.slot_40), gen_data_00488c04);
    GT_LOAD_P(LocalView_b07_proj_r2_01_NestedView_001d810c_1, frame.slot_44)->u32_e8 = result;
    if (((GT_LOAD_P(u8, frame.slot_40) + (-0xc)) != gen_arru8_00570fd0) && ((state = FUN_0035c804(GT_LOAD_P(u8, frame.slot_40) + (-4), 0xffffffff), state < 1)))
    {
      FUN_0038142c(GT_LOAD_P(u8, frame.slot_40) + (-0xc), &frame.slot_50);
    }
  }
  return FUN_002579ec(&frame.slot_44);
}
