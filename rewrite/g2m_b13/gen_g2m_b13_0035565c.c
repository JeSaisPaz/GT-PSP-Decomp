/* GT PSP EBOOT 0x0035565c - leaf helper */
#include "g2m_b13.h"
void gen_g2m_b13_0035565c(Arg0Object_14c6e1 *value)
{
  u32 offset;
  u32 word;
  u32 delta;
  u32 distance;
  LocalView_g2m_b13_0035565c_ptr *object_ptr;
  u32 stride;
  u32 amount;
  u32 adjustment;
  u32 data_word;
  u32 field_value;
  u32 raw_word;
  u32 bits;
  adjustment = (u32) value->s16_130;
  stride = (u32) value->s16_132;
  offset = adjustment + ((s32) value->s16_134);
  delta = stride + ((s32) value->s16_136);
  if (((s32) ((u32) value->u16_b0)) < ((s32) offset))
  {
    offset = (u32) value->u16_b0;
  }
  bits = 0;
  raw_word = 0;
  field_value = 0xffffffff;
  data_word = 0xffffffff;
  if (((s32) stride) < 0)
  {
    stride = 0;
  }
  if (((s32) ((u32) value->u16_b2)) < ((s32) delta))
  {
    delta = (u32) value->u16_b2;
  }
  if (((s32) adjustment) < 0)
  {
    adjustment = 0;
  }
  if (value->u8_148 != '\0')
  {
    distance = (u32) value->s16_140;
    amount = (u32) value->s16_142;
    if (((s32) adjustment) < ((s32) distance))
    {
      adjustment = distance;
    }
    distance = distance + ((s32) value->s16_144);
    word = amount + ((s32) value->s16_146);
    if (((s32) stride) < ((s32) amount))
    {
      stride = amount;
    }
    if (((s32) distance) < ((s32) offset))
    {
      offset = distance;
    }
    if (((s32) word) < ((s32) delta))
    {
      delta = word;
    }
  }
  if (((s32) adjustment) <= ((s32) offset))
  {
    if (((s32) delta) < ((s32) stride))
    {
      object_ptr = (void *) GT_LOAD_P(LocalView_g2m_b13_0035565c_ptr, value->ptr_5c);
      goto label_1;
    }
    field_value = delta - 1;
    data_word = offset - 1;
    raw_word = adjustment;
    bits = stride;
  }
  object_ptr = (void *) GT_LOAD_P(LocalView_g2m_b13_0035565c_ptr, value->ptr_5c);
  label_1:
  object_ptr->u32_0 = (((bits & 0x3ff) << 10) | 0xd4000000) | (raw_word & 0x3ff);

  object_ptr->u32_4 = (((field_value & 0x3ff) << 10) | 0xd5000000) | (data_word & 0x3ff);
  GT_STORE_P(value->ptr_5c , (void *) (((void *) object_ptr) + 8));
  return;
}
