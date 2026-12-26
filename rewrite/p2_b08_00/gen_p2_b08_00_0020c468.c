/* GT PSP EBOOT 0x0020c468 - leaf helper */
#include "p2_b08_00.h"
void gen_p2_b08_00_0020c468(u32 *object, u32 value2, s32 value3, Arg3Object_bd90b0 *object4)
{
  Frame_0020c468 frame;
  s32 state;
  u32 word;
  LocalView_p2_b08_00_0020c468_obj1 *aux_ptr;
  if (value3 == 0)
  {
    FUN_70d5_0020bd80(&frame.slot_18, value2);
    if (GT_LOAD_P(LocalView_p2_b08_00_NestedView_0020c468_1, frame.slot_18) == 0)
    {
      FUN_00257b7c(gen_str_004a57a4);
      word = 0;
    }
    else
    {
      word = GT_LOAD_P(LocalView_p2_b08_00_NestedView_0020c468_1, frame.slot_18)->u32_60;
    }
    FUN_00293a6c(&frame.slot_14, (word & 0xfffff) >> 0x13);
    if (object != (&frame.slot_14))
    {
      FUN_00257ad8(object, frame.slot_14);
    }
    FUN_002579ec(&frame.slot_14);
    FUN_002579ec(&frame.slot_18);
  }
  else
    if (value3 == 1)
  {
    aux_ptr = GT_LOAD_P(LocalView_p2_b08_00_0020c468_obj1, object4->ptr_0);
    if (aux_ptr == 0)
    {
      FUN_00257b7c(gen_str_004a5714);
      state = 0;
    }
    state = GT_LOAD_FN(Vcall_0020c468_1, ((Vtable_0020c468_ptr *) GT_LOAD_P(void, *(GT_PTR32(void) *) aux_ptr))->ptr_30)(aux_ptr);
    if (state == 0)
    {
      FUN_70d5_0020bd80(&frame.slot_20, value2);
      if (GT_LOAD_P(LocalView_p2_b08_00_0020c468_obj1, frame.slot_20) == 0)
      {
        FUN_00257b7c(gen_str_004a57a4);
        state = 0;
      }
      GT_LOAD_FN(Vcall_0020c468_2, ((Vtable_0020c468_ptr *) GT_LOAD_P(void, *(GT_PTR32(void) *) GT_LOAD_P(LocalView_p2_b08_00_0020c468_obj1, frame.slot_20)))->ptr_1b0)(GT_LOAD_P(LocalView_p2_b08_00_0020c468_obj1, frame.slot_20));
      FUN_002579ec(&frame.slot_20);
    }
    else
    {
      FUN_70d5_0020bd80(&frame.slot_1c, value2);
      if (GT_LOAD_P(LocalView_p2_b08_00_0020c468_obj1, frame.slot_1c) == 0)
      {
        FUN_00257b7c(gen_str_004a57a4);
        state = 0;
      }
      GT_LOAD_FN(Vcall_0020c468_2, ((Vtable_0020c468_ptr *) GT_LOAD_P(void, *(GT_PTR32(void) *) GT_LOAD_P(LocalView_p2_b08_00_0020c468_obj1, frame.slot_1c)))->ptr_1b4)(GT_LOAD_P(LocalView_p2_b08_00_0020c468_obj1, frame.slot_1c));
      FUN_002579ec(&frame.slot_1c);
    }
  }
  return;
}
