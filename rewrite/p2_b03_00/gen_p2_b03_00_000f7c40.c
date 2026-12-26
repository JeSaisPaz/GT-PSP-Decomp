/* GT PSP EBOOT 0x000f7c40 - leaf helper */
#include "p2_b03_00.h"
s32 gen_p2_b03_00_000f7c40(Arg0Object_bd53eb *value)
{
  s32 state;
  LocalView_p2_b03_00_000f7c40_tmp2 *object_ptr;
  LocalView_p2_b03_00_000f7c40_ptr *item_ptr;
  item_ptr = GT_LOAD_P(LocalView_p2_b03_00_000f7c40_ptr, value->ptr_2c);
  object_ptr = GT_LOAD_P(void, item_ptr->voidptr_0);
  state = 0;
  if (object_ptr != 0)
  {
    state = 0;
    if (GT_LOAD_P(LocalView_p2_b03_00_NestedView_000f7c40_1, object_ptr->ptr_4)->s32_2c == 0)
    {
      state = FUN_00102398(((void *) object_ptr) + 0x34);
      if (state == 0)
      {
        state = 0;
      }
      else
      {
        state = item_ptr->s32_0 + 0x6c;
      }
    }
  }
  return state;
}
