/* GT PSP EBOOT 0x000d8df8 - leaf helper */
#include "p3_alclean_03.h"
s32 p3al_p3_alclean_03_000d8df8(Arg0Object_51ca93 *value, void *value2)
{
  u8 word;
  LocalView_p3_alclean_03_000d8df8_ptr *object_ptr;
  LocalView_p3_alclean_03_000d8df8_tmp *item_ptr;
  s32 offset;
  s32 delta;
  s32 distance;
  s32 state;
  distance = 0;
  delta = 0;
  offset = 0;
  while (1)
  {
    state = FUN_73c9_000d5f80(value);
    word = state <= offset;
    offset = offset + 1;
    if (word)
      break;
    item_ptr = (LocalView_p3_alclean_03_000d8df8_tmp *) (((u8 *) GT_LOAD_P(LocalView_p3_alclean_03_000d8df8_tmp, value->ptr_c0)) + delta);
    delta = delta + 0x2f8;
    if ((item_ptr->s32_4 == 1) && ((object_ptr = GT_LOAD_P(LocalView_p3_alclean_03_000d8df8_ptr, item_ptr->ptr_c), object_ptr != 0)))
    {
      item_ptr = (void *) GT_LOAD_FN(Vcall_000d8df8_1, GT_LOAD_P(Vtable_000d8df8_ptr, object_ptr->ptr_0)->ptr_4c)(object_ptr);
      distance = distance + ((u32) (item_ptr == value2));
    }
  }

  return distance;
}
