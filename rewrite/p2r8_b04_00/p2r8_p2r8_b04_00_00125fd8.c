/* GT PSP EBOOT 0x00125fd8 - leaf helper */
#include "p2r8_b04_00.h"
s32 p2r8_p2r8_b04_00_00125fd8(s8 *object)
{
  s32 state;
  LocalView_p2r8_b04_00_00125fd8_ptr *object_ptr;
  s32 offset;
  LocalView_p2r8_b04_00_00125fd8_ptr2 *item_ptr;
  if (object == 0)
  {
    object = (void *) gen_str_0049dab4;
  }
  offset = 0;
  if (GT_LOAD_P(void, gen_ptr_00572a14) == 0)
  {
    offset = 0;
  }
  else
  {
    item_ptr = 0;
    state = ((u32 *) GT_LOAD_P(void, gen_ptr_00572a14))[1];
    object_ptr = GT_LOAD_P(void, gen_ptr_00572a14);
    while (1)
    {
      offset = offset + 1;
      state = FUN_00125d98(state, object);
      if (offset == 1)
      {
        item_ptr = (void *) object_ptr;
      }
      if (state != 0)
      {
        return state;
      }
      object_ptr = GT_LOAD_P(LocalView_p2r8_b04_00_00125fd8_ptr, object_ptr->ptr_0);
      if (object_ptr == 0)
        break;
      state = object_ptr->s32_4;
    }

    if (offset == 1)
    {
      offset = GT_LOAD_P(LocalView_p2r8_b04_00_NestedView_00125fd8_1, item_ptr->ptr_4)->s32_4;
    }
    else
    {
      offset = 0;
    }
  }
  return offset;
}
