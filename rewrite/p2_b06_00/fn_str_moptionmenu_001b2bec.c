/* GT PSP EBOOT 0x001b2bec - leaf helper */
#include "p2_b06_00.h"
void fn_str_moptionmenu_001b2bec(u32 *object, u32 value2, s32 value3, Arg3Object_d04521 *object4)
{
  Frame_001b2bec frame;
  s8 state;
  s32 status;
  LocalView_p2_b06_00_001b2bec_ptr *object_ptr;
  if (value3 == 0)
  {
    FUN_70d5_001b2204(&frame.slot_1c, value2);
    if (GT_LOAD_P(LocalView_p2_b06_00_NestedView_001b2bec_1, frame.slot_1c) == 0)
    {
      FUN_00257b7c(gen_str_004a1920);
      state = '\0';
    }
    else
    {
      state = GT_LOAD_P(LocalView_p2_b06_00_NestedView_001b2bec_1, frame.slot_1c)->s8_15a;
    }
    FUN_00281b1c(frame.slot_18, state != '\0');
    if (object != frame.slot_18)
    {
      FUN_8cdc_00257ad8(object, frame.slot_18[0]);
    }
    FUN_002579ec(frame.slot_18);
    FUN_002579ec(&frame.slot_1c);
  }
  else
    if (value3 == 1)
  {
    FUN_70d5_001b2204(&frame.slot_20, value2);
    if (GT_LOAD_P(LocalView_p2_b06_00_NestedView_001b2bec_2, frame.slot_20) == 0)
    {
      FUN_00257b7c(gen_str_004a1920);
      object_ptr = GT_LOAD_P(LocalView_p2_b06_00_001b2bec_ptr, object4->ptr_0);
    }
    else
    {
      object_ptr = GT_LOAD_P(LocalView_p2_b06_00_001b2bec_ptr, object4->ptr_0);
    }
    if (object_ptr == 0)
    {
      FUN_00257b7c(gen_str_004a1908);
      status = 0;
    }
    else
    {
      status = (s32) (__UINTPTR_TYPE__) GT_LOAD_P(Vtable_001b2bec_ptr, object_ptr->ptr_0);
    }
    status = GT_LOAD_FN(Vcall_001b2bec_1, GT_LOAD_P(Vtable_001b2bec_ptr, object_ptr->ptr_0)->ptr_3c)(object_ptr);
    GT_LOAD_P(LocalView_p2_b06_00_NestedView_001b2bec_2, frame.slot_20)->u8_15a = status != 0;
    FUN_002579ec(&frame.slot_20);
  }
  return;
}
