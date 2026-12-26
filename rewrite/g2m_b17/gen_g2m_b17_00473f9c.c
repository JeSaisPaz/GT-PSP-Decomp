/* GT PSP EBOOT 0x00473f9c - leaf helper */
#include "g2m_b17.h"
s32 gen_g2m_b17_00473f9c(Arg0Object_658ec8 *value, void *value2, s32 value3, u32 value4, u32 value5, u32 value6, float fvalue7, float fvalue8)
{
  Frame_00473f9c frame;
  u32 word;
  s32 offset;
  s32 *aux_ptr;
  s32 delta;
  s32 distance;
  word = value->u32_2c;
  if (GT_LOAD_P(void, value->voidptr_90) == 0)
  {
    FUN_003569fc();
  }
  offset = GT_LOAD_FN(Vcall_00473f9c_1, GT_LOAD_P(Vtable_00473f9c_obj1, ((LocalView_g2m_b17_00473f9c_obj1 *) GT_LOAD_P(void, value->voidptr_90))->ptr_0)->ptr_18)(((LocalView_g2m_b17_00473f9c_obj1 *) GT_LOAD_P(void, value->voidptr_90)), value2, gt_ptr_from_u32(value3), gt_ptr_from_u32(value4), gt_ptr_from_u32(value5), gt_ptr_from_u32(value6), fvalue7, fvalue8);
  if (((offset != 0) && ((word & 0x10) != 0)) && (value->u8_81 == '\0'))
  {
    frame.slot_30 = 0x400;
    ((u32 *) frame.slot_2c)[0] = value->s32_18 - value->s32_14;
    if ((value->s8_82 == '\0') && (1 < value->u32_7c))
    {
      ((u32 *) frame.slot_2c)[0] = value->u32_7c - 1;
    }
    aux_ptr = (void *) frame.slot_2c;
    if (0x3ff < ((s32) (((u32) ((u32 *) frame.slot_2c)[0]))))
    {
      aux_ptr = &frame.slot_30;
    }
    if ((*aux_ptr) <= value3)
    {
      distance = value->s32_14 - value->s32_10;
      offset = FUN_0035d7e4(((void *) value) + 0x24, value->s32_10, distance, value2, value3);
      if (offset != (value3 + distance))
      {
        delta = offset - distance;
        if (offset <= distance)
        {
          delta = 0;
        }
        return delta;
      }
      delta = value->s32_78;
      value->s32_4 = delta;
      value->s32_8 = delta;
      value->s32_c = delta;
      if (((value->u32_2c & 0x10) == 0) || (value->u32_7c < 2))
      {
        value->u32_14 = 0;
        value->u32_10 = 0;
        value->u32_18 = 0;
        value->u8_82 = 1;
      }
      else
      {
        value->u32_18 = (delta + value->u32_7c) + (-1);
        value->s32_14 = delta;
        value->s32_10 = delta;
        value->u8_82 = 1;
      }
      delta = offset - distance;
      if (offset <= distance)
      {
        delta = 0;
      }
      return delta;
    }
  }
  offset = FUN_0046f160(value, value2, value3);
  return offset;
}
