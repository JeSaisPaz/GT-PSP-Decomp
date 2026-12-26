/* GT PSP EBOOT 0x003dfc80 - leaf helper */
#include "p2r9g_b15_00.h"
LocalView_p2r9g_b15_00_003dfc80_ptr *p2r9g_p2r9g_b15_00_003dfc80(Arg0Object_373ae5 *value, s32 value2, s32 value3)
{
  u32 state;
  LocalView_p2r9g_b15_00_003dfc80_tmp2 *object_ptr;
  u32 offset;
  LocalView_p2r9g_b15_00_003dfc80_ptr *item_ptr;
  u32 delta;
  offset = value3 - 1;
  item_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b15_00_003dfc80_ptr, value->ptr_4);
  delta = (offset + value2) & (~offset);
  if (item_ptr == 0)
  {
    return 0;
  }
  state = item_ptr->s32_18;
  while (1)
  {
    if (state < delta)
    {
      item_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b15_00_003dfc80_ptr, item_ptr->ptr_8);
    }
    else
    {
      object_ptr = (LocalView_p2r9g_b15_00_003dfc80_tmp2 *) ((__INTPTR_TYPE__) (((u8 *) ((__INTPTR_TYPE__) ((~offset) & (offset + item_ptr->s32_14)))) - ((u8 *) GT_LOAD_P(void, item_ptr->voidptr_14))));
      if (((u32) ((__UINTPTR_TYPE__) (((void *) object_ptr) + delta))) <= state)
      {
        if (object_ptr != 0)
        {
          object_ptr = (void *) FUN_003dfbd0(value, item_ptr, gt_u32_from_ptr(object_ptr));
          if (object_ptr == 0)
          {
            return 0;
          }
          state = item_ptr->s32_18;
        }
        if (delta == state)
        {
          object_ptr = (void *) GT_LOAD_P(void, item_ptr->voidptr_4);
        }
        else
        {
          item_ptr = (void *) FUN_8f78_003dfbd0(value, item_ptr, delta);
          if (item_ptr == 0)
          {
            return 0;
          }
          object_ptr = (void *) GT_LOAD_P(void, item_ptr->voidptr_4);
        }
        if (object_ptr == 0)
        {
          GT_STORE_P(GT_LOAD_P(LocalView_p2r9g_b15_00_003dfc80_ptr, item_ptr->ptr_0)->ptr_0 , (void *) GT_LOAD_P(LocalView_p2r9g_b15_00_003dfc80_ptr, item_ptr->ptr_8));
        }
        else
        {
          GT_STORE_P(object_ptr->ptr_8 , (void *) GT_LOAD_P(LocalView_p2r9g_b15_00_003dfc80_ptr, item_ptr->ptr_8));
        }
        if (GT_LOAD_P(LocalView_p2r9g_b15_00_003dfc80_ptr, item_ptr->ptr_8) == 0)
        {
          GT_STORE_P(item_ptr->ptr_0 , (void *) (&value->ptr_8));
        }
        else
        {
          GT_LOAD_P(LocalView_p2r9g_b15_00_003dfc80_ptr, item_ptr->ptr_8)->s32_4 = item_ptr->s32_4;
          GT_STORE_P(item_ptr->ptr_0 , (void *) (&value->ptr_8));
        }
        item_ptr->s32_4 = 0;
        GT_STORE_P(item_ptr->ptr_8 , (void *) GT_LOAD_P(LocalView_p2r9g_b15_00_003dfc80_ptr, value->ptr_8));
        if (GT_LOAD_P(LocalView_p2r9g_b15_00_003dfc80_ptr, value->ptr_8) != 0)
        {
          GT_STORE_P(GT_LOAD_P(LocalView_p2r9g_b15_00_003dfc80_ptr, value->ptr_8)->ptr_4 , (void *) item_ptr);
        }
        GT_STORE_P(value->ptr_8 , (void *) item_ptr);
        return item_ptr;
      }
      item_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b15_00_003dfc80_ptr, item_ptr->ptr_8);
    }
    if (item_ptr == 0)
      break;
    state = item_ptr->s32_18;
  }

  return 0;
}
