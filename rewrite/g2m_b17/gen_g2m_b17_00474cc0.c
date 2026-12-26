/* GT PSP EBOOT 0x00474cc0 - leaf helper */
#include "g2m_b17.h"
Arg2Object_5f4a0e *gen_g2m_b17_00474cc0(Arg2Object_5f4a0e *object, Arg1Object_c89bcd *value2, Arg2Object_5f4a0e *object3)
{
  Frame_00474cc0 frame;
  u32 result;
  s32 state;
  u32 call_result;
  result = object3->u32_0;
  call_result = object3->u32_4;
  frame.slot_4c = object3->u32_1c;
  frame.slot_60 = object3->u32_8;
  frame.slot_5c = object3->u32_c;
  frame.slot_58 = object3->u32_10;
  frame.slot_54 = object3->u32_14;
  frame.slot_50 = object3->u32_18;
  object->u32_0 = 0xffffffff;
  object->u32_4 = 0xffffffff;
  object->u32_8 = 0;
  object->u32_c = 0;
  object->u32_10 = 0;
  object->u32_14 = 0;
  object->u32_18 = 0;
  object->u32_1c = 0;
  frame.slot_68 = result;
  frame.slot_64 = call_result;
  state = FUN_0035d534(((void *) value2) + 0x24);
  if (state != 0)
  {
    if (value2->u8_8c != '\0')
    {
      state = ((u32) (value2->s32_8 != value2->s32_4)) + value2->s32_84;
      value2->u32_4 = value2->u32_78;
      value2->s32_8 = state;
      value2->u32_c = value2->u32_88;
      value2->s32_84 = state;
      value2->u8_8c = 0;
    }
    frame.slot_80 = frame.slot_60;
    frame.slot_7c = frame.slot_5c;
    frame.slot_78 = frame.slot_58;
    frame.slot_74 = frame.slot_54;
    frame.slot_70 = frame.slot_50;
    frame.slot_6c = frame.slot_4c;
    FUN_00473b74(&frame.slot_40, value2, result, call_result, 0, &frame.slot_80);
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
