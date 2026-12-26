/* GT PSP EBOOT 0x00209a4c - leaf helper */
#include "p2_b08_00.h"
void gen_p2_b08_00_00209a4c(u32 *object, u32 value2, s32 value3, Arg3Object_b5aa4e *object4)
{
  Frame_00209a4c frame;
  s16 word;
  u32 result;
  s32 value;
  LocalView_p2_b08_00_00209a4c_ptr *object_ptr;
  (void) value2;
  if (value3 == 0)
  {
    FUN_002097d0(&frame.slot_1c, value2);
    if (GT_LOAD_P(LocalView_p2_b08_00_NestedView_00209a4c_1, frame.slot_1c) == 0)
    {
      FUN_00257b7c(gen_arru8_004a5574);
      word = -0x67df;
    }
    else
    {
      word = GT_LOAD_P(LocalView_p2_b08_00_NestedView_00209a4c_1, frame.slot_1c)->s16_118;
    }
    FUN_00281b1c(frame.slot_18, (s32) word);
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
    FUN_002097d0(&frame.slot_20, value2);
    if (frame.slot_20 == 0)
    {
      FUN_00257b7c(gen_arru8_004a5574);
      object_ptr = GT_LOAD_P(LocalView_p2_b08_00_00209a4c_ptr, object4->ptr_0);
    }
    else
    {
      object_ptr = GT_LOAD_P(LocalView_p2_b08_00_00209a4c_ptr, object4->ptr_0);
    }
    if (object_ptr == 0)
    {
      FUN_00257b7c(gen_str_004a5484);
      value = 0;
    }
    else
    {
      value = (s32) (__UINTPTR_TYPE__) GT_LOAD_P(Vtable_00209a4c_ptr, object_ptr->ptr_0);
    }
    result = GT_LOAD_FN(Vcall_00209a4c_1, GT_LOAD_P(Vtable_00209a4c_ptr, object_ptr->ptr_0)->ptr_3c)(object_ptr);
    FUN_caf3_002094b0(frame.slot_20, result);
    FUN_4202_002579ec(&frame.slot_20);
  }
  return;
}
