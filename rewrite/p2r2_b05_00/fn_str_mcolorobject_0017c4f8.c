/* GT PSP EBOOT 0x0017c4f8 - leaf helper */
#include "p2r2_b05_00.h"
void fn_str_mcolorobject_0017c4f8(u32 *object, u32 value2, s32 value3, u32 value4)
{
  Frame_0017c4f8 frame;
  FnPtr_0017c4f8_ptr value;
  Vtable_0017c4f8_tmp *object_ptr;
  if (value3 == 0)
  {
    FUN_70d5_0017a844(&frame.slot_2c, value2);
    if (frame.slot_2c == 0)
    {
      FUN_00257b7c(gen_str_0049f400);
    }
    FUN_002002f4(&frame.slot_28, frame.slot_2c + 0x100);
    if (object != (&frame.slot_28))
    {
      FUN_00257ad8(object, frame.slot_28);
    }
    FUN_002579ec(&frame.slot_28);
    FUN_4202_002579ec(&frame.slot_2c);
  }
  else
    if (value3 == 1)
  {
    FUN_001ffe58(&frame.slot_24, value4);
    FUN_70d5_0017a844(&frame.slot_30, value2);
    if (GT_LOAD_P(LocalView_p2r2_b05_00_0017c4f8_obj1, frame.slot_30) == 0)
    {
      FUN_00257b7c(gen_str_0049f400);
    }
    object_ptr = GT_LOAD_P(void, ((GT_PTR32(void) *) (GT_LOAD_P(LocalView_p2r2_b05_00_0017c4f8_obj1, frame.slot_30)))[0]);
    value = GT_LOAD_FN(FnPtr_0017c4f8_ptr, object_ptr->ptr_1bc);
    if (frame.slot_24 == 0)
    {
      FUN_00257b7c(gen_str_0049f6a8);
    }
    (*value)(GT_LOAD_P(LocalView_p2r2_b05_00_0017c4f8_obj1, frame.slot_30), frame.slot_24 + 0x20);
    FUN_002579ec(&frame.slot_30);
    FUN_4202_002579ec(&frame.slot_24);
  }
  return;
}
