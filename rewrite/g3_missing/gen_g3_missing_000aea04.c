/* GT PSP EBOOT 0x000aea04 - leaf helper */
#include "g3_missing.h"
s32 gen_g3_missing_000aea04(Arg0Object_0ff2f4 *value, u32 value2, void *value3)
{
  s32 result;
  u32 *aux_ptr;
  s32 *temp_ptr;
  u32 word;
  if (((s32) value2) < 0)
  {
    result = 0;
  }
  else
  {
    result = 0;
    if (((s32) value2) < value->s32_2e0)
    {
      if (((s32) value2) < 0)
      {
        aux_ptr = (void *) ((((u8 *) GT_LOAD_P(void, value->voidptr_2f0)) + ((s32) (((~value2) >> 5) * (-4)))) + (-4));
        word = 0;
      }
      else
      {
        aux_ptr = (void *) (((u8 *) GT_LOAD_P(void, value->voidptr_2f0)) + ((value2 >> 5) * 4));
        word = value2 & 0x1f;
      }
      result = 0;
      if (((*aux_ptr) & (1 << word)) == 0)
      {
        FUN_000b0080(((void *) value) + 0x310, 0);
        result = value->s32_2dc + (value2 * 0x400);
        FUN_000b0ae8(result, value3);
        temp_ptr = (void *) GT_LOAD_P(void, value->voidptr_2ec);
        *temp_ptr = result;
        GT_STORE_P(value->ptr_2ec , (s32 *) (((u8 *) temp_ptr) + 4));
        if (((s32) value2) < 0)
        {
          aux_ptr = (void *) ((((u8 *) GT_LOAD_P(void, value->voidptr_2f0)) + ((s32) (((~value2) >> 5) * (-4)))) + (-4));
          value2 = 0;
        }
        else
        {
          aux_ptr = (void *) (((u8 *) GT_LOAD_P(void, value->voidptr_2f0)) + ((value2 >> 5) * 4));
          value2 = value2 & 0x1f;
        }
        *aux_ptr = (*aux_ptr) | (1 << value2);
      }
    }
  }
  return result;
}
