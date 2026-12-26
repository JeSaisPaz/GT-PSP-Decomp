/* GT PSP EBOOT 0x00445c28 - leaf helper */
#include "p3_v10_r8u_t07.h"
u32 *p3v10_p3_v10_r8u_t07_00445c28(Arg0Object_e295ef *value, u32 *object2, u32 *object3)
{
  Frame_00445c28 frame;
  s32 state;
  u32 word;
  u32 data_word;
  u32 field_value;
  LocalView_p3_v10_r8u_t07_00445c28_ptr *object_ptr;
  LocalView_p3_v10_r8u_t07_00445c28_ptr *item_ptr;
  u32 *aux_ptr;
  u32 *temp_ptr;
  u32 *call_ptr;
  s32 offset;
  state = ((s32) ((u32) (((((u8 *) GT_LOAD_P(void, value->ptr_4)) - ((u8 *) object3))) >> 2) * 0x3cf3cf3du));
  call_ptr = object2;
  if (0 < state)
  {
    offset = 0;
    temp_ptr = object3;
    do
    {
      object_ptr = (void *) temp_ptr;
      item_ptr = (void *) call_ptr;
      do
      {
        word = object_ptr->u32_4;
        data_word = object_ptr->u32_8;
        field_value = object_ptr->u32_c;
        item_ptr->u32_0 = object_ptr->u32_0;
        object_ptr = ((void *) object_ptr) + 0x10;
        aux_ptr = ((void *) item_ptr) + 0x10;
        item_ptr->u32_4 = word;
        item_ptr->u32_8 = data_word;
        item_ptr->u32_c = field_value;
        item_ptr = (void *) aux_ptr;
      }
      while (((void *) object_ptr) != ((u32 *) (((u8 *) temp_ptr) + 80)));
      offset = offset + 1;
      temp_ptr = (u32 *) (((u8 *) temp_ptr) + 84);
      *aux_ptr = object_ptr->u32_0;
      call_ptr = (u32 *) (((u8 *) call_ptr) + 84);
    }
    while (state != offset);
  }
  FUN_00443024(call_ptr, GT_LOAD_P(void, value->ptr_4), frame.slot_20);
  GT_STORE_P(value->ptr_4 , ((u8 *) GT_LOAD_P(void, value->ptr_4)) - ((((u8 *) object3) - ((u8 *) object2)) & 0xfffffffcU));
  return object2;
}
