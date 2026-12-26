/* GT PSP EBOOT 0x000aec48 - leaf helper */
#include "g3_missing.h"
void gen_g3_missing_000aec48(Arg0Object_c06dfd *value, u32 value2)
{
  Frame_000aec48 frame;
  u32 *aux_ptr;
  u32 *temp_ptr;
  u32 word;
  if ((-1) < ((s32) value2))
  {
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
      if (((*aux_ptr) & (1 << word)) != 0)
      {
        FUN_000b0080(((void *) value) + 0x310, 0);
        FUN_000b0638(value->s32_2dc + (value2 * 0x400));
        frame.slot_30[0] = (value2 * 0x400) + value->s32_2dc;
        temp_ptr = (void *) FUN_003ad2ac(value->u32_2e4, GT_LOAD_P(s32, value->ptr_2ec), frame.slot_30);
        GT_STORE_P(value->ptr_2ec , (void *) temp_ptr);
        if (temp_ptr != ((void *) (((u8 *) GT_LOAD_P(void, value->voidptr_2e4)) + (value->s32_2e8 * 4))))
        {
          *temp_ptr = 0;
        }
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
        *aux_ptr = (*aux_ptr) & (~(1 << value2));
      }
    }
  }
  return;
}
