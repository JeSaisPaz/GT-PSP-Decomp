/* GT PSP EBOOT 0x002d8348 - leaf helper */
#include "p2r9g_b11_00.h"
u8 *fn_sgxres_002d8348(u32 value, s32 value2, u32 value3, s32 value4)
{
  Frame_002d8348 frame;
  LocalView_p2r9g_b11_00_002d8348_tmp *object_ptr;
  LocalView_p2r9g_b11_00_002d8348_tmp2 *item_ptr;
  s32 offset;
  s32 delta;
  object_ptr = (void *) fn_sgxres_002d7278(value, gen_str_0048cec4);
  if (object_ptr == 0)
  {
    return 0;
  }
  if (object_ptr->s32_14 == 0)
  {
    return 0;
  }
  if (value2 == 1)
  {
    item_ptr = (void *) FUN_002d7f4c(value, value3, frame.slot_30);
    if (item_ptr == 0)
    {
      return 0;
    }
    delta = 0;
    if (0 < frame.slot_30[0])
    {
      do
      {
        if (value4 < item_ptr->s8_18)
        {
          offset = item_ptr->s32_8;
        }
        else
          if (item_ptr->s8_19 < value4)
        {
          offset = item_ptr->s32_8;
        }
        else
        {
          if (item_ptr->s32_4 != 0)
            break;
          offset = item_ptr->s32_8;
        }
        delta = delta + 1;
        item_ptr = ((void *) item_ptr) + offset;
      }
      while (delta < frame.slot_30[0]);
    }
    if (frame.slot_30[0] <= delta)
    {
      return 0;
    }
    item_ptr = (void *) GT_LOAD_P(void, item_ptr->voidptr_4);
  }
  else
  {
    if (value2 < 2)
    {
      if (value2 != 0)
        goto label_1;
      item_ptr = (void *) fn_str_findwave_303a_002d7e98(value, value3, 0);
    }
    else
    {
      if (value2 != 2)
      {
        label_1:
        if ((gen_data_004dbb3c & 1) == 0)
        {
          return 0;
        }

        fn_str_s_s_d_s_9c4c_002d43b8(GT_LOAD_P(void, gen_ptr_004dbb40), gen_str_0048cd44, 0x446, gen_str_0048ced0, value2);
        return 0;
      }
      item_ptr = (void *) FUN_002d7fe0(value, value3, value4);
    }
    if (item_ptr == 0)
    {
      return 0;
    }
    item_ptr = (void *) GT_LOAD_P(void, item_ptr->voidptr_4);
  }
  if (item_ptr == 0)
  {
    return gen_arru8_0048ce14;
  }
  return ((u8 *) gt_ptr_from_u32((u32) (__UINTPTR_TYPE__) ((u8 *) GT_LOAD_P(void, object_ptr->voidptr_14)) + (u32) (__UINTPTR_TYPE__) item_ptr));
}
