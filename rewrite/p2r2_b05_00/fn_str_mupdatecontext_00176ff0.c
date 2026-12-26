/* GT PSP EBOOT 0x00176ff0 - leaf helper */
#include "p2r2_b05_00.h"
void fn_str_mupdatecontext_00176ff0(u32 *object, u32 value2, s32 value3, Arg3Object_45b178 *object4)
{
  Frame_00176ff0 frame;
  u32 result;
  s32 state;
  LocalView_p2r2_b05_00_00176ff0_ptr *object_ptr;
  FnPtr_00176ff0_ptr2 word;
  Vtable_00176ff0_tmp2 *item_ptr;
  (void) value2;
  if (value3 == 1)
  {
    FUN_70d5_00174000(&frame.slot_24, value2);
    if (GT_LOAD_P(LocalView_p2r2_b05_00_00176ff0_obj1, frame.slot_24) == 0)
    {
      FUN_00257b7c(gen_str_0049ef94);
    }
    item_ptr = GT_LOAD_P(void, ((GT_PTR32(void) *) (GT_LOAD_P(LocalView_p2r2_b05_00_00176ff0_obj1, frame.slot_24)))[0]);
    object_ptr = GT_LOAD_P(LocalView_p2r2_b05_00_00176ff0_ptr, object4->ptr_0);
    word = GT_LOAD_FN(FnPtr_00176ff0_ptr2, item_ptr->ptr_108);
    if (object_ptr == 0)
    {
      FUN_00257b7c(gen_str_0049ef84);
    }
    result = GT_LOAD_FN(Vcall_00176ff0_1, GT_LOAD_P(Vtable_00176ff0_ptr, object_ptr->ptr_0)->ptr_3c)(object_ptr);
    (*word)(&frame.slot_2c, GT_LOAD_P(LocalView_p2r2_b05_00_00176ff0_obj1, frame.slot_24), result);
    FUN_002692d4(&frame.slot_28, &frame.slot_2c);
    if (object != (&frame.slot_28))
    {
      FUN_00257ad8(object, frame.slot_28);
    }
    FUN_002579ec(&frame.slot_28);
    if (((GT_LOAD_P(u8, frame.slot_2c) + (-0xc)) != gen_arru8_00570fd0) && ((state = FUN_9ed2_0035c804(GT_LOAD_P(u8, frame.slot_2c) + (-4), 0xffffffff), state < 1)))
    {
      FUN_0038142c(GT_LOAD_P(u8, frame.slot_2c) + (-0xc), frame.slot_30);
    }
    FUN_002579ec(&frame.slot_24);
  }
  return;
}
