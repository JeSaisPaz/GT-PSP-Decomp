/* GT PSP EBOOT 0x002e74cc - leaf helper */
#include "p2r9s_b11_00.h"
void p2r9s_p2r9s_b11_00_002e74cc(void)
{
  Frame_002e74cc frame;
  u8 word;
  u8 result;
  u32 state;
  s32 offset;
  u8 value;
  LocalView_p2r9s_b11_00_002e74cc_tmp3 *object_ptr;
  void *cursor;
  s32 delta;
  u32 distance;
  s32 stride;
  u64 call_result;
  frame.slot_440[1] = 0;
  frame.slot_440[0] = 0;
  if (gen_data_0053df68 != 0)
  {
    frame.slot_440[1] = (s32) (((s32) gen_data_0053df88) <= ((s32) gen_data_0053df90));
  }
  word = gen_data_0053df98 < gen_data_0053dfa0;
  stride = gen_data_0053df9c - gen_data_0053dfa4;
  distance = gen_data_0053df98 - gen_data_0053dfa0;
  delta = 0;
  frame.slot_440[2] = (u32) (gen_data_0053df38 != 0);
  if (0 < ((s32) gen_data_0053db70))
  {
    cursor = 0;
    do
    {
      object_ptr = gen_data_0053db6c + cursor;
      offset = object_ptr->s32_18;
      object_ptr->s32_30 = object_ptr->s32_28;
      object_ptr->s32_34 = object_ptr->s32_2c;
      if (frame.slot_440[offset] != 0)
      {
        if (((u8) object_ptr->s8_5) < '\x01')
        {
          if (offset == 1)
          {
            result = object_ptr->u8_4 & 0xfd;
            value = result | 0x20;
            if ((*((s8 *) (((u8 *) GT_LOAD_P(void, gen_ptr_0053df80)) + (object_ptr->s32_1c * 0x6c)))) != '\0')
            {
              value = result | 0x22;
            }
            if (((object_ptr->u8_4 & 1) != 0) && ((value & 6) == 0))
            {
              value = value | 0x10;
            }
            state = object_ptr->s32_28 + distance;
            call_result = (((u64) ((object_ptr->s32_2c + (stride - ((u32) word))) + ((u32) (state < distance)))) << 32) | ((u32) state);
            object_ptr->u8_4 = value;
            label_1:
            object_ptr->u64_28 = call_result;

            offset = object_ptr->s32_c;
          }
          else
            if (offset < 2)
          {
            offset = object_ptr->s32_c;
          }
          else
          {
            if (offset == 2)
            {
              value = object_ptr->u8_4;
              result = FUN_002e9c78(object_ptr->u32_1c);
              object_ptr->u8_4 = (value & 1) | (result & 0xfe);
              call_result = FUN_002e9cf4(object_ptr->u32_1c);
              goto label_1;
            }
            offset = object_ptr->s32_c;
          }
          object_ptr->s32_c = offset + 1;
        }
        else
        {
          object_ptr->s8_5 = ((u8) object_ptr->s8_5) + (-1);
        }
      }
      delta = delta + 1;
      cursor = cursor + 0x38;
    }
    while (((s32) delta) < ((s32) gen_data_0053db70));
  }
  if ((gen_data_0053df68 != 0) && (frame.slot_440[1] != 0))
  {
    gen_data_0053df88 = FUN_002e861c();
  }
  return;
}
