/* GT PSP EBOOT 0x004739c8 - leaf helper */
#include "g2s_split.h"
s32 gen_g2s_split_004739c8(Arg0Object_c1ecf3 *value, s32 value2)
{
  Frame_004739c8 frame;
  u8 word;
  s32 offset;
  u32 data_word;
  u8 *aux_ptr;
  u8 *temp_ptr;
  word = value2 == (-1);
  if ((value->u32_2c & 0x10) == 0)
  {
    return -1;
  }
  if (value->u8_81 != '\0')
  {
    return -1;
  }
  aux_ptr = (void *) GT_LOAD_P(void, value->voidptr_10);
  temp_ptr = (void *) GT_LOAD_P(void, value->voidptr_14);
  frame.slot_20[0] = (u8) value2;
  if (aux_ptr < temp_ptr)
  {
    if (word)
    {
      offset = fn_str_basic_filebuf_m_convert_to_e_004733a4(value, aux_ptr, temp_ptr - aux_ptr);
      if (offset == 0)
      {
        return -1;
      }
      data_word = value->u32_2c;
    }
    else
    {
      *temp_ptr = frame.slot_20[0];
      offset = value->s32_14 + 1;
      value->s32_14 = offset;
      offset = fn_str_basic_filebuf_m_convert_to_e_802a_004733a4(value, GT_LOAD_P(void, value->voidptr_10), offset - value->s32_10);
      if (offset == 0)
      {
        return -1;
      }
      data_word = value->u32_2c;
    }
    offset = value->s32_78;
    value->s32_4 = offset;
    value->s32_8 = offset;
    value->s32_c = offset;
    if (((data_word & 0x10) == 0) || (value->u32_7c < 2))
    {
      if (value2 == (-1))
      {
        value2 = 0;
      }
      value->u32_18 = 0;
      value->u32_14 = 0;
      value->u32_10 = 0;
      return value2;
    }
    value->u32_18 = (offset + value->u32_7c) + (-1);
    value->s32_14 = offset;
    value->s32_10 = offset;
  }
  else
  {
    if (value->u32_7c < 2)
    {
      if ((!word) && ((offset = fn_str_basic_filebuf_m_convert_to_e_004733a4(value, frame.slot_20, 1), offset == 0)))
      {
        return -1;
      }
      if (value2 == (-1))
      {
        value2 = 0;
      }
      value->u8_82 = 1;
      return value2;
    }
    aux_ptr = (void *) GT_LOAD_P(void, value->voidptr_78);
    value->u8_82 = 1;
    GT_STORE_P(value->ptr_18 , (void *) (((u8 *) gt_ptr_from_u32((u32) (__UINTPTR_TYPE__) aux_ptr + (u32) (__UINTPTR_TYPE__) ((void *) (((u8 *) GT_LOAD_P(void, value->voidptr_7c)) - 1))))));
    GT_STORE_P(value->ptr_4 , (void *) ((void *) aux_ptr));
    GT_STORE_P(value->ptr_8 , (void *) ((void *) aux_ptr));
    GT_STORE_P(value->ptr_c , (void *) ((void *) aux_ptr));
    GT_STORE_P(value->ptr_14 , (void *) ((void *) aux_ptr));
    GT_STORE_P(value->ptr_10 , (void *) ((void *) aux_ptr));
    if (!word)
    {
      *aux_ptr = frame.slot_20[0];
      value->s32_14 = value->s32_14 + 1;
      if (value2 == (-1))
      {
        value2 = 0;
      }
      return value2;
    }
  }
  if (value2 == (-1))
  {
    value2 = 0;
  }
  return value2;
}
