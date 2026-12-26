/* GT PSP EBOOT 0x00269698 - leaf helper */
#include "p2_b09_00.h"
void fn_str_basic_string_erase_00269698(Arg0Object_4d9e03 *value, u32 *object2, u32 value3, Arg3Object_663a7c *object4)
{
  Frame_00269698 frame;
  u8 word;
  u32 offset;
  s32 state;
  u32 delta;
  u32 result;
  LocalView_p2_b09_00_00269698_ptr *object_ptr;
  void *aux_ptr;
  void *temp_ptr;
  s32 status;
  (void) value3;
  object_ptr = GT_LOAD_P(LocalView_p2_b09_00_00269698_ptr, object4->ptr_0);
  temp_ptr = &value->voidptr_14;
  if (object_ptr == 0)
  {
    FUN_00257b7c(gen_str_004ac6b8);
  }
  GT_LOAD_FN(Vcall_00269698_1, GT_LOAD_P(Vtable_00269698_ptr, object_ptr->ptr_0)->ptr_c)(&frame.slot_24, object_ptr);
  offset = FUN_00389750(temp_ptr, GT_LOAD_P(u8, frame.slot_24), 0, *((u32 *) (GT_LOAD_P(u8, frame.slot_24) + (-0xc))));
  if (((GT_LOAD_P(u8, frame.slot_24) + (-0xc)) != gen_arru8_00570fd0) && ((state = FUN_9ed2_0035c804(GT_LOAD_P(u8, frame.slot_24) + (-4), 0xffffffff), state < 1)))
  {
    FUN_0038142c(GT_LOAD_P(u8, frame.slot_24) + (-0xc), frame.slot_2f);
  }
  if (offset == 0xffffffff)
  {
    word = 0;
  }
  else
  {
    object_ptr = GT_LOAD_P(LocalView_p2_b09_00_00269698_ptr, object4->ptr_0);
    if (object_ptr == 0)
    {
      FUN_00257b7c(gen_str_004ac6b8);
      state = 0;
    }
    else
    {
      (void) state;
    }
    GT_LOAD_FN(Vcall_00269698_1, GT_LOAD_P(Vtable_00269698_ptr, object_ptr->ptr_0)->ptr_c)(&frame.slot_2c, object_ptr);
    delta = *((u32 *) (((u8 *) GT_LOAD_P(void, value->voidptr_14)) + (-0xc)));
    if (delta < offset)
    {
      FUN_00356edc(gen_str_004ac740);
    }
    delta = delta - offset;
    result = *((u32 *) (GT_LOAD_P(u8, frame.slot_2c) + (-0xc)));
    if (delta <= (*((u32 *) (GT_LOAD_P(u8, frame.slot_2c) + (-0xc)))))
    {
      result = delta;
    }
    FUN_df20_0038234c(temp_ptr, offset, result, 0);
    word = 1;
  }
  FUN_002692d4(&frame.slot_28, temp_ptr);
  if (object2 != (&frame.slot_28))
  {
    FUN_00257ad8(object2, frame.slot_28);
  }
  FUN_002579ec(&frame.slot_28);
  if ((word && ((GT_LOAD_P(u8, frame.slot_2c) + (-0xc)) != gen_arru8_00570fd0)) && ((status = FUN_9ed2_0035c804(GT_LOAD_P(u8, frame.slot_2c) + (-4), 0xffffffff), status < 1)))
  {
    FUN_0038142c(GT_LOAD_P(u8, frame.slot_2c) + (-0xc), &frame.slot_30);
  }
  return;
}
