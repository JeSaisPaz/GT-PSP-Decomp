/* GT PSP EBOOT 0x002bd87c - leaf helper */
#include "p3_alclean_05.h"
s32 p3al_p3_alclean_05_002bd87c(Arg0Object_98b879 *value, void *value2)
{
  void *aux_ptr;
  LocalView_p3_alclean_05_002bd87c_tmp2 *object_ptr;
  s32 offset;
  s32 state;
  void *cursor;
  object_ptr = GT_LOAD_P(LocalView_p3_alclean_05_002bd87c_tmp2, value->ptr_30);
  if (((object_ptr != 0) && (value2 != 0)) && (object_ptr->s16_10 != 0))
  {
    offset = 0;
    cursor = GT_LOAD_P(void, value->voidptr_34);
    while (1)
    {
      object_ptr = FUN_002bd788(value, ((void *) object_ptr) + (*((s32 *) ((offset * 4) + cursor))));
      if ((object_ptr != 0) && ((state = FUN_d1d3_003778c4(object_ptr, value2), state == 0)))
      {
        return offset;
      }
      object_ptr = GT_LOAD_P(LocalView_p3_alclean_05_002bd87c_tmp2, value->ptr_30);
      offset = offset + 1;
      if (((s32) ((u32) object_ptr->u16_10)) <= offset)
        break;
      cursor = GT_LOAD_P(void, value->voidptr_34);
    }

  }
  return -1;
}
