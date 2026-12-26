/* GT PSP EBOOT 0x0017de40 - leaf helper */
#include "p2r2_b05_00.h"
void fn_str_mtooltipface_0017de40(u32 *object, u32 value2, s32 value3, Arg3Object_c7bdf9 *object4)
{
  Frame_0017de40 frame;
  s32 word;
  LocalView_p2r2_b05_00_0017de40_ptr *object_ptr;
  float value_f;
  (void) value2;
  if (value3 == 0)
  {
    FUN_70d5_0017a844(&frame.slot_1c, value2);
    if (frame.slot_1c == 0)
    {
      FUN_00257b7c(gen_str_0049f400);
    }
    value_f = FUN_0017f3ac(frame.slot_1c + 0xf0);
    FUN_c667_00283eec(frame.slot_18, value_f);
    if (object != frame.slot_18)
    {
      FUN_8cdc_00257ad8(object, frame.slot_18[0]);
    }
    FUN_002579ec(frame.slot_18);
    FUN_4202_002579ec(&frame.slot_1c);
  }
  else
    if (value3 == 1)
  {
    FUN_70d5_0017a844(&frame.slot_20, value2);
    if (frame.slot_20 == 0)
    {
      FUN_00257b7c(gen_str_0049f400);
      object_ptr = GT_LOAD_P(LocalView_p2r2_b05_00_0017de40_ptr, object4->ptr_0);
    }
    else
    {
      object_ptr = GT_LOAD_P(LocalView_p2r2_b05_00_0017de40_ptr, object4->ptr_0);
    }
    if (object_ptr == 0)
    {
      FUN_00257b7c(gen_str_0049f390);
      word = 0;
    }
    else
    {
      word = (s32) (__UINTPTR_TYPE__) GT_LOAD_P(Vtable_0017de40_ptr, object_ptr->ptr_0);
    }
    GT_LOAD_FN(Vcall_0017de40_1, GT_LOAD_P(Vtable_0017de40_ptr, object_ptr->ptr_0)->ptr_54)(object_ptr);
    FUN_4202_002579ec(&frame.slot_20);
  }
  return;
}
