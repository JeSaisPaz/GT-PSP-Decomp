/* GT PSP EBOOT 0x00131640 - leaf helper */
#include "b04_course_04.h"
u32 gen_b04_course_04_00131640(Arg0Object_e3677d *object, u32 value2, u32 value3, u32 value4)
{
  Frame_00131640 frame;
  u32 result;
  s32 state;
  (void) value2;
  result = FUN_001323fc();
  state = FUN_001328dc(result, ((u64) value4 << 32) | value3);
  result = 0;
  if (state != 0)
  {
    result = FUN_001323fc();
    FUN_00132584(result, ((u64) value4 << 32) | value3, &frame);
    if ((frame.slot_148 != (-1)) || ((result = 0, frame.slot_144 != (-1))))
    {
      result = FUN_001323fc();
      state = FUN_001328dc(result, ((u64) frame.slot_144 << 32) | frame.slot_148);
      result = 0;
      if (state != 0)
      {
        result = FUN_001323fc();
        FUN_00132584(result, ((u64) frame.slot_144 << 32) | frame.slot_148, ((u8 *) &frame) + 24);
        FUN_0012e2cc(object);
        object->u32_0 = frame.slot_150;
        object->u32_4 = frame.slot_14c;
        object->u32_18 = frame.slot_138;
        object->u32_8 = value3;
        object->u32_c = value4;
        object->u32_1c = frame.slot_134;
        object->u32_20 = frame.slot_130;
        object->u32_24 = frame.slot_12c;
        object->u32_28 = frame.slot_110;
        object->u32_2c = frame.slot_10c;
        object->u32_30 = frame.slot_e0;
        object->u32_34 = frame.slot_dc;
        object->u32_38 = frame.slot_f0;
        object->u32_3c = frame.slot_ec;
        object->u32_40 = frame.slot_e8;
        object->u32_44 = frame.slot_e4;
        object->u32_48 = frame.slot_128;
        object->u32_4c = frame.slot_124;
        object->u32_50 = frame.slot_80;
        object->u32_54 = frame.slot_7c;
        object->u32_58 = frame.slot_78;
        object->u32_5c = frame.slot_74;
        object->u32_60 = frame.slot_70;
        object->u32_64 = frame.slot_6c;
        object->u32_68 = frame.slot_f8;
        object->u32_6c = frame.slot_f4;
        object->u32_70 = frame.slot_100;
        object->u32_74 = frame.slot_fc;
        object->u32_78 = frame.slot_108;
        object->u32_7c = frame.slot_104;
        object->u32_80 = frame.slot_c8;
        object->u32_84 = frame.slot_c4;
        object->u32_88 = frame.slot_c0;
        object->u32_8c = frame.slot_bc;
        object->u32_90 = frame.slot_b8;
        object->u32_94 = frame.slot_b4;
        object->u32_98 = frame.slot_b0;
        object->u32_9c = frame.slot_ac;
        object->u32_a0 = frame.slot_d8;
        object->u32_a4 = frame.slot_d4;
        object->u32_a8 = frame.slot_d0;
        object->u32_ac = frame.slot_cc;
        object->u32_b0 = frame.slot_90;
        object->u32_b4 = frame.slot_8c;
        object->u32_b8 = frame.slot_98;
        object->u32_bc = frame.slot_94;
        object->u32_c0 = frame.slot_88;
        object->u32_c4 = frame.slot_84;
        object->u32_c8 = frame.slot_a0;
        object->u32_cc = frame.slot_9c;
        object->u32_d0 = frame.slot_a8;
        object->u32_d4 = frame.slot_a4;
        object->u32_d8 = frame.slot_120;
        object->u32_dc = frame.slot_11c;
        object->u32_e0 = frame.slot_118;
        object->u32_e4 = frame.slot_114;
        object->u32_e8 = 0xffffffff;
        object->u32_ec = 0xffffffff;
        if (object->u32_18 == (-1))
        {
          if (object->u32_1c == (-1))
          {
            return 0;
          }
          state = object->u32_20;
        }
        else
        {
          state = object->u32_20;
        }
        if (state == (-1))
        {
          if (object->u32_24 == (-1))
          {
            return 0;
          }
          state = object->u32_28;
        }
        else
        {
          state = object->u32_28;
        }
        if (state == (-1))
        {
          if (object->u32_2c == (-1))
          {
            return 0;
          }
          state = object->u32_30;
        }
        else
        {
          state = object->u32_30;
        }
        if (state == (-1))
        {
          if (object->u32_34 == (-1))
          {
            return 0;
          }
          state = object->u32_38;
        }
        else
        {
          state = object->u32_38;
        }
        if (state == (-1))
        {
          if (object->u32_3c == (-1))
          {
            return 0;
          }
          state = object->u32_40;
        }
        else
        {
          state = object->u32_40;
        }
        if (state == (-1))
        {
          if (object->u32_44 == (-1))
          {
            return 0;
          }
          state = object->u32_48;
        }
        else
        {
          state = object->u32_48;
        }
        if (state == (-1))
        {
          if (object->u32_4c == (-1))
          {
            return 0;
          }
          state = object->u32_50;
        }
        else
        {
          state = object->u32_50;
        }
        if (state == (-1))
        {
          if (object->u32_54 == (-1))
          {
            return 0;
          }
          state = object->u32_58;
        }
        else
        {
          state = object->u32_58;
        }
        if (state == (-1))
        {
          if (object->u32_5c == (-1))
          {
            return 0;
          }
          state = object->u32_60;
        }
        else
        {
          state = object->u32_60;
        }
        if ((state != (-1)) || ((result = 0, object->u32_64 != (-1))))
        {
          FUN_00130238(object);
          object->u8_10 = 0;
          if ((frame.slot_140 != (-1)) || (frame.slot_13c != (-1)))
          {
            FUN_001314cc(object, 0, frame.slot_140, frame.slot_13c);
          }
          state = FUN_0012ad70(object);
          result = 1;
          if (state == 0)
          {
            result = 0;
          }
        }
      }
    }
  }
  return result;
}
