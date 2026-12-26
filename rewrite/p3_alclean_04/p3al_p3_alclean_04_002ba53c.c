/* GT PSP EBOOT 0x002ba53c - leaf helper */
#include "p3_alclean_04.h"
void p3al_p3_alclean_04_002ba53c(u32 value, s32 value2, void *value3, u32 value4)
{
  Frame_002ba53c frame;
  u64 word;
  s64 data_word;
  s8 *aux_ptr;
  void *temp_ptr;
  s32 offset;
  s32 delta;
  s32 distance;
  s8 *call_ptr;
  s32 stride;
  s64 state;
  if ((value2 < 1) && ((value2 != 0) || (value == 0)))
  {
    FUN_440f_00378830(value3, gen_arrs8_004b0684, value4);
  }
  else
  {
    temp_ptr = fn_str_gameregioncode_002b9c28();
    offset = FUN_aae9_00331fd8(temp_ptr, gen_arru8_004b0688);
    frame.slot_72[1] = 0;
    if (offset == 0)
    {
      word = (u64) value;
      value = (u32) (word * 100);
      value2 = ((s32) ((word * 100) >> 0x20)) + (value2 * 100);
    }
    offset = 0x3f;
    aux_ptr = frame.slot_72;
    data_word = (((u64) value2) << 32) | ((u32) value);
    do
    {
      call_ptr = aux_ptr;
      offset = offset + (-1);
      if (offset == (-1))
      {
        frame.slot_b0[0] = '?';
        call_ptr = frame.slot_b0;
        break;
      }
      state = FUN_0036b518((s32) data_word, (s32) (((u64) data_word) >> 0x20), 10, 0);
      *call_ptr = ((((s8) state) * (-10)) + ((s8) data_word)) + '0';
      aux_ptr = (void *) (((u8 *) call_ptr) + (-1));
      data_word = state;
    }
    while (state != 0);
    offset = FUN_192f_00331f60(call_ptr);
    frame.slot_31 = 0;
    delta = 0x3f;
    if (0 < offset)
    {
      call_ptr = (void *) ((((u8 *) call_ptr) + offset) + (-1));
      distance = 0;
      stride = 0x3e;
      do
      {
        distance = distance + 1;
        delta = stride + (-1);
        frame.slot_72[stride + 2] = *call_ptr;
        if ((distance == ((distance / 3) * 3)) && (distance < offset))
        {
          if (gen_data_00565524 == 3)
          {
            frame.slot_72[stride + 1] = ' ';
          }
          else
            if (((s32) gen_data_00565524) < 3)
          {
            frame.slot_72[stride + 1] = ',';
          }
          else
            if (((s32) gen_data_00565524) < 9)
          {
            frame.slot_72[stride + 1] = '.';
          }
          else
          {
            frame.slot_72[stride + 1] = ',';
          }
          delta = stride + (-2);
        }
        call_ptr = (void *) (((u8 *) call_ptr) + (-1));
        stride = delta;
      }
      while (distance < offset);
      delta = delta + 1;
    }
    FUN_440f_00378830(value3, (s8 *) ((((u8 *) frame.slot_72) + delta) + 2), value4);
  }
  return;
}
