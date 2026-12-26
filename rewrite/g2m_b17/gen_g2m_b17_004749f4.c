/* GT PSP EBOOT 0x004749f4 - leaf helper */
#include "g2m_b17.h"
Arg0Object_5f4a0e *gen_g2m_b17_004749f4(Arg0Object_5f4a0e *object, Arg1Object_b5ee6a *value2, u32 value3, s32 value4, s32 value5, u32 value6, float fvalue7)
{
  Frame_004749f4 frame;
  u32 offset;
  LocalView_g2m_b17_004749f4_ptr *object_ptr;
  u32 state;
  s32 delta;
  s32 distance;
  object_ptr = (void *) GT_LOAD_P(LocalView_g2m_b17_004749f4_ptr, value2->ptr_90);
  if ((object_ptr == 0) || ((state = GT_LOAD_FN(Vcall_004749f4_3, GT_LOAD_P(Vtable_004749f4_ptr, object_ptr->ptr_0)->ptr_14)(object_ptr, value2, gt_ptr_from_u32(value3), gt_ptr_from_u32(value4), gt_ptr_from_u32(value5), gt_ptr_from_u32(value6), fvalue7), ((s32) state) < 0)))
  {
    state = 0;
  }
  object->u32_4 = 0xffffffff;
  object->u32_0 = 0xffffffff;
  object->u32_8 = 0;
  object->u32_c = 0;
  object->u32_10 = 0;
  object->u32_14 = 0;
  object->u32_18 = 0;
  object->u32_1c = 0;
  delta = FUN_0035d534(((void *) value2) + 0x24);
  if ((delta != 0) && ((0 < ((s32) state)) || ((value3 == 0) && (value4 == 0))))
  {
    offset = (u32) (((u64) value3) * ((u64) state));
    if (value2->u8_8c != '\0')
    {
      delta = ((u32) (value2->s32_8 != value2->s32_4)) + value2->s32_84;
      value2->u32_4 = value2->u32_78;
      value2->s32_8 = delta;
      value2->u32_c = value2->u32_88;
      value2->s32_84 = delta;
      value2->u8_8c = 0;
    }
    frame.slot_60 = value2->u32_30;
    frame.slot_5c = value2->u32_34;
    frame.slot_58 = value2->u32_38;
    frame.slot_54 = value2->u32_3c;
    frame.slot_50 = value2->u32_40;
    frame.slot_4c = value2->u32_44;
    delta = (((s32) ((((u64) value3) * ((u64) state)) >> 0x20)) + (value3 * (((s32) state) >> 0x1f))) + (state * value4);
    state = offset;
    if ((((u8) value2->s8_81) != '\0') && (value5 == 1))
    {
      distance = GT_LOAD_FN(Vcall_004749f4_1, GT_LOAD_P(Vtable_004749f4_obj1, ((LocalView_g2m_b17_004749f4_obj1 *) GT_LOAD_P(LocalView_g2m_b17_004749f4_ptr, value2->ptr_90))->ptr_0)->ptr_18)(((LocalView_g2m_b17_004749f4_obj1 *) GT_LOAD_P(LocalView_g2m_b17_004749f4_ptr, value2->ptr_90)), gt_ptr_from_u32(*((u32 *) (((void *) value2) + 0x40))), gt_ptr_from_u32(*((u32 *) (((void *) value2) + 0x44))), gt_ptr_from_u32(*((u8 *) (((void *) value2) + 0x81))), gt_ptr_from_u32(*((u32 *) (((void *) value2) + 0x34))), gt_ptr_from_u32(*((u32 *) (((void *) value2) + 0x38))));
      if (distance == 0)
      {
        distance = GT_LOAD_FN(Vcall_004749f4_2, GT_LOAD_P(Vtable_004749f4_obj1, ((LocalView_g2m_b17_004749f4_obj1 *) GT_LOAD_P(LocalView_g2m_b17_004749f4_ptr, value2->ptr_90))->ptr_0)->ptr_1c)(GT_LOAD_P(LocalView_g2m_b17_004749f4_ptr, value2->ptr_90), &value2->u32_60, value2->u32_94, value2->u32_9c, value2->s32_8 - value2->s32_4);
        frame.slot_60 = value2->u32_60;
        distance = (value2->s32_94 + distance) - value2->s32_a0;
        state = offset + distance;
        frame.slot_5c = value2->u32_64;
        frame.slot_58 = value2->u32_68;
        frame.slot_54 = value2->u32_6c;
        frame.slot_50 = value2->u32_70;
        frame.slot_4c = value2->u32_74;
        delta = (((u32) (state < offset)) + delta) + (distance >> 0x1f);
      }
      else
      {
        distance = value2->s32_8 - value2->s32_c;
        state = offset + distance;
        delta = (((u32) (state < offset)) + delta) + (distance >> 0x1f);
      }
    }
    FUN_00473b74(&frame.slot_40, value2, state, delta, value5, &frame.slot_60);
    object->u32_4 = frame.slot_3c;
    object->u32_0 = frame.slot_40;
    object->u32_8 = frame.slot_38;
    object->u32_c = frame.slot_34;
    object->u32_10 = frame.slot_30;
    object->u32_14 = frame.slot_2c;
    object->u32_18 = frame.slot_28;
    object->u32_1c = frame.slot_24;
  }
  return object;
}
