/* GT PSP EBOOT 0x000996b8 - leaf helper */
#include "p2r6_b02_00.h"
u32 p2r6_p2r6_b02_00_000996b8(Arg0Object_d38f58 *object, u32 value2)
{
  Vtable_000996b8_ptr *object_ptr;
  void *cursor;
  LocalView_p2r6_b02_00_000996b8_tmp2 *item_ptr;
  u32 offset;
  item_ptr = GT_LOAD_P(LocalView_p2r6_b02_00_000996b8_tmp2, object->ptr_0);
  FUN_003304e0(item_ptr);
  if (item_ptr->s32_30 != 0)
  {
    offset = 0;
    cursor = GT_LOAD_P(void, item_ptr->voidptr_28);
    while (1)
    {
      object_ptr = (offset * 8) + cursor;
      offset = offset + 1;
      GT_LOAD_FN(Vcall_000996b8_1, object_ptr->ptr_4)(*((u32 *) object_ptr), value2);
      if (item_ptr->u32_30 <= offset)
        break;
      cursor = GT_LOAD_P(void, item_ptr->voidptr_28);
    }

  }
  return FUN_0033057c(item_ptr);
}
