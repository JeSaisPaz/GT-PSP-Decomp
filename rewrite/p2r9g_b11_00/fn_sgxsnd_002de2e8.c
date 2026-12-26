/* GT PSP EBOOT 0x002de2e8 - leaf helper */
#include "p2r9g_b11_00.h"
void fn_sgxsnd_002de2e8(u32 value, s32 value2, s32 value3)
{
  u8 word;
  s32 offset;
  LocalView_p2r9g_b11_00_002de2e8_tmp2 *object_ptr;
  LocalView_p2r9g_b11_00_002de2e8_ptr *item_ptr;
  s32 buffer[4];
  if (value < 0x20)
  {
    word = value2 < (-0x1000);
    if (0x1000 < value2)
    {
      value2 = 0x1000;
    }
    if (word)
    {
      value2 = -0x1000;
    }
    word = value3 < (-0x1000);
    if (0x1000 < value3)
    {
      value3 = 0x1000;
    }
    if (word)
    {
      value3 = -0x1000;
    }
    if (gen_arru8_0053c6a8[value * 2] == value2)
    {
      if (gen_arru8_0053c6ac[value * 2] == value3)
      {
        return;
      }
      gen_arru8_0053c6ac[value * 2] = value3;
    }
    else
    {
      gen_arru8_0053c6ac[value * 2] = value3;
    }
    gen_arru8_0053c6a8[value * 2] = value2;
    FUN_002e7808();
    object_ptr = (LocalView_p2r9g_b11_00_002de2e8_tmp2 *) ((__INTPTR_TYPE__) (((u8 *) __builtin_alloca(((gen_data_0053c69c * 4) + 0xfU) & 0xfffffff0) - (u8 *) buffer)));
    item_ptr = ((void *) gt_ptr_from_u32((u32) (__UINTPTR_TYPE__) ((void *) object_ptr) + (u32) (__UINTPTR_TYPE__) buffer));
    offset = FUN_192f_002da268(((void *) gt_ptr_from_u32((u32) (__UINTPTR_TYPE__) ((void *) object_ptr) + (u32) (__UINTPTR_TYPE__) buffer)));
    FUN_002e782c();
    if (0 < offset)
    {
      object_ptr = GT_LOAD_P(void, *((GT_PTR32(void) *) (((void *) gt_ptr_from_u32((u32) (__UINTPTR_TYPE__) ((void *) object_ptr) + (u32) (__UINTPTR_TYPE__) buffer)))));
      while (1)
      {
        offset = offset + (-1);
        item_ptr = ((void *) item_ptr) + 4;
        if (((u32) ((s32) object_ptr->s16_20)) == value)
        {
          FUN_002d9f88(object_ptr, 1);
        }
        if (offset == 0)
          break;
        object_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b11_00_002de2e8_tmp2, item_ptr->ptr_0);
      }

    }
  }
  else
    if ((gen_data_004dbb3c & 1) != 0)
  {
    fn_str_s_s_d_s_9c4c_002d43b8(GT_LOAD_P(void, gen_ptr_004dbb40), gen_str_0048cfe4, 0xcf5, gen_str_0048d40c, value);
  }
  return;
}
