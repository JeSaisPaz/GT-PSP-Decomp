/* GT PSP EBOOT 0x0017c71c - leaf helper */
#include "p2r2_b05_00.h"
void fn_str_mtooltipface_0017c71c(u32 *object, u32 value2, s32 value3, Arg3Object_6ed01a *object4)
{
  Frame_0017c71c frame;
  s32 state;
  LocalView_p2r2_b05_00_0017c71c_ptr *object_ptr;
  (void) value2;
  if (value3 == 0)
  {
    FUN_70d5_0017a844(&frame.slot_34, value2);
    if (frame.slot_34 == 0)
    {
      FUN_00257b7c(gen_str_0049f400);
    }
    FUN_cf73_002692d4(frame.slot_30, frame.slot_34 + 0x120);
    if (object != frame.slot_30)
    {
      FUN_8cdc_00257ad8(object, frame.slot_30[0]);
    }
    FUN_002579ec(frame.slot_30);
    FUN_4202_002579ec(&frame.slot_34);
  }
  else
    if (value3 == 1)
  {
    FUN_70d5_0017a844(&frame.slot_38, value2);
    if (GT_LOAD_P(LocalView_p2r2_b05_00_NestedView_0017c71c_1, frame.slot_38) == 0)
    {
      FUN_00257b7c(gen_str_0049f400);
      object_ptr = GT_LOAD_P(LocalView_p2r2_b05_00_0017c71c_ptr, object4->ptr_0);
    }
    else
    {
      object_ptr = GT_LOAD_P(LocalView_p2r2_b05_00_0017c71c_ptr, object4->ptr_0);
    }
    if (object_ptr == 0)
    {
      FUN_00257b7c(gen_str_0049f390);
      state = 0;
    }
    else
    {
      state = (s32) (__UINTPTR_TYPE__) GT_LOAD_P(Vtable_0017c71c_ptr, object_ptr->ptr_0);
    }
    GT_LOAD_FN(Vcall_0017c71c_1, GT_LOAD_P(Vtable_0017c71c_ptr, object_ptr->ptr_0)->ptr_c)(&frame.slot_3c, object_ptr);
    FUN_6c6e_003815e0((LocalView_p2r2_b05_00_NestedView_0017c71c_1 *) (((u8 *) GT_LOAD_P(LocalView_p2r2_b05_00_NestedView_0017c71c_1, frame.slot_38)) + 0x120), &frame.slot_3c);
    GT_LOAD_P(LocalView_p2r2_b05_00_NestedView_0017c71c_1, frame.slot_38)->u8_1b4 = 1;
    if (((GT_LOAD_P(u8, frame.slot_3c) + (-0xc)) != gen_arru8_00570fd0) && ((state = FUN_9ed2_0035c804(GT_LOAD_P(u8, frame.slot_3c) + (-4), 0xffffffff), state < 1)))
    {
      FUN_0038142c(GT_LOAD_P(u8, frame.slot_3c) + (-0xc), frame.slot_40);
    }
    FUN_002579ec(&frame.slot_38);
  }
  return;
}
