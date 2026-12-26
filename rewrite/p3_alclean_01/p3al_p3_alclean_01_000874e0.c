/* GT PSP EBOOT 0x000874e0 - leaf helper */
#include "p3_alclean_01.h"
void p3al_p3_alclean_01_000874e0(Arg0Object_27040f *value, void *value2, u16 *object3, void *value4)
{
  Frame_000874e0 frame;
  u16 result;
  LocalView_p3_alclean_01_000874e0_tmp *object_ptr;
  void *aux_ptr;
  void *temp_ptr;
  u16 *call_ptr;
  void *cursor;
  void *data_ptr;
  if ((s32) (__INTPTR_TYPE__) value4 > 0)
  {
    cursor = 0;
    object_ptr = GT_LOAD_P(void, value->voidptr_4);
    call_ptr = object3;
    while (1)
    {
      result = *call_ptr;
      temp_ptr = GT_LOAD_P(void, object_ptr->voidptr_620);
      data_ptr = FUN_7faa_000d2358(value2);
      FUN_000cee78(temp_ptr, result, data_ptr);
      cursor = cursor + 1;
      data_ptr = FUN_000d6788(value->u32_4, result);
      call_ptr = (u16 *) (((u8 *) call_ptr) + 2);
      FUN_000cc89c(data_ptr);
      if (value4 == cursor)
        break;
      object_ptr = GT_LOAD_P(void, value->voidptr_4);
    }

    object_ptr = 0;
    result = *object3;
    while (1)
    {
      frame.slot_c8 = (u32) result;
      object_ptr = ((void *) object_ptr) + 1;
      object3 = (u16 *) (((u8 *) object3) + 2);
      frame.slot_d0[0] = 9;
      FUN_0008f6a4(GT_LOAD_P(void, value->voidptr_18), frame.slot_d0);
      if (value4 == object_ptr)
        break;
      result = *object3;
    }

  }
  return;
}
