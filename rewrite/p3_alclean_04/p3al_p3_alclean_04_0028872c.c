/* GT PSP EBOOT 0x0028872c - leaf helper */
#include "p3_alclean_04.h"
void p3al_p3_alclean_04_0028872c(Arg0Object_f3da91 *value, u32 value2)
{
  Frame_0028872c frame;
  u8 word;
  LocalView_p3_alclean_04_0028872c_tmp *object_ptr;
  u32 result;
  LocalView_p3_alclean_04_0028872c_tmp3 *item_ptr;
  s32 offset;
  u32 call_result;
  u32 delta;
  delta = 0;
  object_ptr = (void *) GT_LOAD_P(LocalView_p3_alclean_04_0028872c_tmp3, value->ptr_38);
  while (1)
  {
    item_ptr = GT_LOAD_P(LocalView_p3_alclean_04_0028872c_tmp3, object_ptr->ptr_c);
    offset = delta * 4;
    word = ((u32) ((GT_LOAD_P(u8, object_ptr->ptr_10) - ((u8 *) item_ptr)) >> 2)) <= delta;
    delta = delta + 1;
    if (word)
      break;
    call_result = *((u32 *) (((void *) item_ptr) + offset));
    result = FUN_00261a54(value2);
    FUN_002885d0(value, call_result, result);
  }

  item_ptr = GT_LOAD_P(LocalView_p3_alclean_04_0028872c_tmp3, value->ptr_38);
  FUN_00358094(item_ptr);
  FUN_00426a40(item_ptr->u32_c, item_ptr->u32_10, frame.slot_30);
  object_ptr = GT_LOAD_P(void, item_ptr->voidptr_c);
  if (object_ptr != 0)
  {
    thunk_FUN_00331254(object_ptr, ((GT_LOAD_P(u8, item_ptr->ptr_14) - ((u8 *) object_ptr)) >> 2) << 2, 4);
  }
  FUN_00265d68(((void *) item_ptr) + 8);
  thunk_FUN_00331254(item_ptr, 0x18, 4);
  return;
}
