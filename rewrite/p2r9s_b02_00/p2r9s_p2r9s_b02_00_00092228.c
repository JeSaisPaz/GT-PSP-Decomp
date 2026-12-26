/* GT PSP EBOOT 0x00092228 - leaf helper */
#include "p2r9s_b02_00.h"
u32 p2r9s_p2r9s_b02_00_00092228(Arg0Object_bb3575 *object)
{
  Frame_00092228 frame;
  u16 word;
  u16 value;
  u16 data_word;
  s32 state;
  LocalView_p2r9s_b02_00_00092228_ptr *object_ptr;
  u32 field_value;
  u32 raw_word;
  u32 bits;
  LocalView_p2r9s_b02_00_00092228_ptr2 *item_ptr;
  LocalView_p2r9s_b02_00_00092228_ptr3 *node_ptr;
  u32 *aux_ptr;
  if ((object->s32_6c != 0) && ((state = GT_LOAD_FN(Vcall_00092228_1, GT_LOAD_P(Vtable_00092228_object, object->ptr_0)->ptr_24)(object), state != 0)))
  {
    object_ptr = (void *) FUN_00127b10(object->s32_6c);
    aux_ptr = ((void *) object_ptr) + 0x20;
    node_ptr = (void *) (&frame.slot_30);
    item_ptr = (void *) (&frame.slot_30);
    if ((((u32) ((__UINTPTR_TYPE__) object_ptr)) & 3) == 0)
    {
      do
      {
        field_value = object_ptr->u32_4;
        raw_word = object_ptr->u32_8;
        bits = object_ptr->u32_c;
        node_ptr->u32_0 = object_ptr->u32_0;
        object_ptr = ((void *) object_ptr) + 0x10;
        node_ptr->u32_4 = field_value;
        node_ptr->u32_8 = raw_word;
        node_ptr->u32_c = bits;
        node_ptr = ((void *) node_ptr) + 0x10;
      }
      while (((void *) object_ptr) != aux_ptr);
    }
    else
    {
      do
      {
        word = object_ptr->u16_2;
        value = object_ptr->u16_4;
        data_word = object_ptr->u16_6;
        item_ptr->u16_0 = object_ptr->u16_0;
        object_ptr = (void *) (&object_ptr->u32_8);
        item_ptr->u16_2 = word;
        item_ptr->u16_4 = value;
        item_ptr->u16_6 = data_word;
        item_ptr = (LocalView_p2r9s_b02_00_00092228_ptr2 *) (((u8 *) item_ptr) + 8);
      }
      while (((void *) object_ptr) != aux_ptr);
    }
    object = ((void *) object) + 0x100;
    state = FUN_00127538(object, &frame.slot_30);
    if (state == 0)
    {
      FUN_193a_001274b0(object, &frame.slot_30);
    }
    else
    {
      FUN_193a_001274b0(object, &frame.slot_30);
      if ((frame.slot_28 < 1) && (frame.slot_26 < 1))
      {
        return 1;
      }
    }
  }
  return 0;
}
