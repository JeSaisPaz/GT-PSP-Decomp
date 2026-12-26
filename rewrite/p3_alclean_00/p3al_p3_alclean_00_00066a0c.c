/* GT PSP EBOOT 0x00066a0c - leaf helper */
#include "p3_alclean_00.h"
void p3al_p3_alclean_00_00066a0c(void *value, u32 value2)
{
  LocalView_p3_alclean_00_00066a0c_tmp *object_ptr;
  LocalView_p3_alclean_00_00066a0c_ptr *item_ptr;
  s32 offset;
  s32 state;
  if (value2 < 8)
  {
    object_ptr = (value2 * 4) + value;
    if (object_ptr->s32_24 != 0)
    {
      item_ptr = GT_LOAD_P(void, object_ptr->voidptr_24);
      offset = 0;
      do
      {
        state = offset + 1;
        GT_LOAD_FN(Vcall_00066a0c_1, GT_LOAD_P(Vtable_00066a0c_ptr, item_ptr->ptr_0)->ptr_14)(item_ptr, offset, 0);
        item_ptr = GT_LOAD_P(void, object_ptr->voidptr_24);
        offset = state;
      }
      while (state != 3);
      FUN_0007a1c8(item_ptr, 0);
    }
    *((u32 *) (((value2 * 4) + value) + 0x24)) = 0;
  }
  return;
}
