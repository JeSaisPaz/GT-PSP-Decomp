/* GT PSP EBOOT 0x0020e658 - leaf helper */
#include "p2r9s_b08_00.h"
u32 p2r9s_p2r9s_b08_00_0020e658(Arg0Object_164291 *object, u32 *object2)
{
  Frame_0020e658 frame;
  s32 *aux_ptr;
  void *temp_ptr;
  u32 word;
  s32 state;
  s32 value;
  LocalView_p2r9s_b08_00_0020e658_ptr2 *object_ptr;
  LocalView_p2r9s_b08_00_0020e658_ptr3 *item_ptr;
  s32 *call_ptr;
  if (((s8) object->u8_10) == '\0')
  {
    if (object->s32_c == 0)
    {
      return 0;
    }
    temp_ptr = (void *) fn_str_mmanager_0019f348(object->s32_c, object2, frame.slot_a0, &frame.slot_9c);
    if (temp_ptr == 0)
    {
      return 0;
    }
  }
  else
  {
    if (object->u8_11 == '\0')
    {
      FUN_00213710(object2, object);
      FUN_00213818();
      return 1;
    }
    FUN_0030c204(frame.slot_50, *object2, 1);
    aux_ptr = (void *) frame.slot_98;
    call_ptr = (void *) frame.slot_50;
    do
    {
      item_ptr = (void *) call_ptr;
      object_ptr = (void *) aux_ptr;
      temp_ptr = (void *) GT_LOAD_P(void, item_ptr->voidptr_4);
      state = item_ptr->s32_8;
      value = item_ptr->s32_c;
      object_ptr->s32_0 = item_ptr->s32_0;
      call_ptr = ((void *) item_ptr) + 0x10;
      GT_STORE_P(object_ptr->ptr_4 , (void *) temp_ptr);
      object_ptr->s32_8 = state;
      object_ptr->s32_c = value;
      aux_ptr = (void *) (&object_ptr->s32_10);
    }
    while (call_ptr != ((s32 *) (((u8 *) frame.slot_50) + 48)));
    temp_ptr = (void *) ((__INTPTR_TYPE__) (*call_ptr));
    state = item_ptr->s32_14;
    object_ptr->s32_18 = item_ptr->s32_18;
    GT_STORE_P(object_ptr->ptr_10 , (void *) temp_ptr);
    object_ptr->s32_14 = state;
    if (((u32 *) frame.slot_98)[0] != 0)
    {
      return 0;
    }
    GT_STORE_P(frame.slot_9c , (void *) GT_LOAD_P(void, ((GT_PTR32(void) *) frame.slot_98)[4]));
    frame.slot_a0[0] = '\x01';
    temp_ptr = (void *) GT_LOAD_P(void, ((GT_PTR32(void) *) frame.slot_98)[8]);
  }
  state = GT_LOAD_FN(Vcall_0020e658_1, GT_LOAD_P(Vtable_0020e658_object, object->ptr_0)->ptr_1c)(object, temp_ptr, GT_LOAD_P(void, frame.slot_9c), frame.slot_a0[0]);
  word = 1;
  if (state == 0)
  {
    if (frame.slot_a0[0] == '\0')
    {
      word = 0;
    }
    else
    {
      FUN_00331254(temp_ptr);
      word = 0;
    }
  }
  return word;
}
