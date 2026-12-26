/* GT PSP EBOOT 0x001304d8 - leaf helper */
#include "b04_course_04.h"
u32 gen_b04_course_04_001304d8(Arg0Object_ecd8a9 *object, u32 value2)
{
  (void) value2;
  Frame_001304d8 frame;
  u32 result;
  s32 state;
  result = FUN_001323fc();
  FUN_53eb_00132584(result, ((u64) (u32) (object->u32_4) << 32) | (u32) (object->u32_0), &frame.slot_100);
  if ((frame.slot_100 != (-1)) || ((result = 0, frame.slot_fc != (-1))))
  {
    result = FUN_001323fc();
    state = FUN_9718_001328dc(result, ((u64) (u32) (frame.slot_fc) << 32) | (u32) (frame.slot_100));
    result = 0;
    if (state != 0)
    {
      result = FUN_001323fc();
      FUN_53eb_00132584(result, ((u64) (u32) (frame.slot_fc) << 32) | (u32) (frame.slot_100), &frame.slot_e0);
      result = 1;
      if (((((((((object->u32_18 == ((u32) frame.slot_e0)) && ((result = 1, object->u32_1c == ((u32) frame.slot_dc)))) && ((result = 1, object->u32_20 == ((u32) frame.slot_d8)))) && (((result = 1, (object->u32_24 == ((u32) frame.slot_d4)) && ((result = 1, object->u32_28 == ((u32) frame.slot_b8))))) && ((result = 1, (object->u32_2c == ((u32) frame.slot_b4)) && ((result = 1, (object->u32_30 == ((u32) frame.slot_88)) && ((result = 1, object->u32_34 == ((u32) frame.slot_84))))))))) && ((result = 1, object->u32_38 == ((u32) frame.slot_98)))) && ((((result = 1, (object->u32_3c == ((u32) frame.slot_94)) && ((result = 1, object->u32_40 == ((u32) frame.slot_90))))) && ((result = 1, object->u32_44 == ((u32) frame.slot_8c)))) && ((result = 1, (object->u32_48 == ((u32) frame.slot_d0)) && ((result = 1, object->u32_4c == ((u32) frame.slot_cc))))))) && (((result = 1, (object->u32_50 == ((u32) frame.slot_28)) && ((result = 1, (object->u32_54 == ((u32) frame.slot_24)) && ((result = 1, object->u32_68 == ((u32) frame.slot_a0))))))) && ((result = 1, (object->u32_6c == ((u32) frame.slot_9c)) && (((result = 1, (object->u32_70 == ((u32) frame.slot_a8)) && ((result = 1, object->u32_74 == ((u32) frame.slot_a4))))) && ((result = 1, object->u32_78 == ((u32) frame.slot_b0)))))))) && (((((result = 1, (object->u32_7c == ((u32) frame.slot_ac)) && ((result = 1, object->u32_80 == ((u32) frame.slot_70))))) && ((result = 1, (object->u32_84 == ((u32) frame.slot_6c)) && ((result = 1, (object->u32_88 == ((u32) frame.slot_68)) && ((result = 1, object->u32_8c == ((u32) frame.slot_64)))))))) && ((result = 1, object->u32_90 == ((u32) frame.slot_60)))) && (((((result = 1, (object->u32_94 == ((u32) frame.slot_5c)) && ((result = 1, object->u32_98 == ((u32) frame.slot_58))))) && ((result = 1, object->u32_9c == ((u32) frame.slot_54)))) && (((result = 1, (object->u32_a0 == ((u32) frame.slot_80)) && ((result = 1, object->u32_a4 == ((u32) frame.slot_7c))))) && ((result = 1, (object->u32_a8 == ((u32) frame.slot_78)) && ((result = 1, (object->u32_ac == ((u32) frame.slot_74)) && ((result = 1, object->u32_b0 == ((u32) frame.slot_38))))))))) && ((result = 1, (object->u32_b4 == ((u32) frame.slot_34)) && ((((((result = 1, (object->u32_b8 == ((u32) frame.slot_40)) && ((result = 1, object->u32_bc == ((u32) frame.slot_3c))))) && ((result = 1, object->u32_c0 == ((u32) frame.slot_30)))) && ((result = 1, (object->u32_c4 == ((u32) frame.slot_2c)) && ((result = 1, object->u32_c8 == ((u32) frame.slot_48)))))) && ((result = 1, object->u32_cc == ((u32) frame.slot_44)))) && ((result = 1, (object->u32_d0 == ((u32) frame.slot_50)) && ((result = 1, object->u32_d4 == ((u32) frame.slot_4c))))))))))) && ((result = 1, (object->u32_d8 == ((u32) frame.slot_c8)) && (((result = 1, (object->u32_dc == ((u32) frame.slot_c4)) && ((result = 1, object->u32_e0 == ((u32) frame.slot_c0))))) && ((result = 1, object->u32_e4 == ((u32) frame.slot_bc)))))))
      {
        result = 1;
        if (object->u32_f0 == (-1))
        {
          if (object->u32_f4 == (-1))
          {
            result = 1;
            if (object->u32_f8 == (-1))
            {
              if (object->u32_fc == (-1))
              {
                result = 1;
                if ((object->u32_100 == (-1)) && ((result = 1, object->u32_104 == (-1))))
                {
                  if (object->u8_15e == '\0')
                  {
                    result = 0;
                  }
                  else
                  {
                    result = 1;
                  }
                }
              }
              else
              {
                result = 1;
              }
            }
          }
          else
          {
            result = 1;
          }
        }
      }
    }
  }
  return result;
}
