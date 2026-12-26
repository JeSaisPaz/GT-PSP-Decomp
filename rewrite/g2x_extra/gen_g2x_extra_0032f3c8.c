/* GT PSP EBOOT 0x0032f3c8 - leaf helper */
#include "g2x_extra.h"
void gen_g2x_extra_0032f3c8(Arg0Object_a6a748 *value)
{
  Frame_0032f3c8 frame;
  u8 word;
  s32 state;
  u16 status;
  if (value->u8_c == '\0')
  {
    status = 1;
    do
    {
      state = sceCtrlReadBufferPositive_00476bf0(frame.slot_3c, 1);
      if ((-1) < state)
      {
        if ((status != (((u32) GenLoadLE(&frame.slot_38, 2, 2)) & 1)) && ((status = ((u32) GenLoadLE(&frame.slot_38, 2, 2)) & 1, (frame.slot_38 & 0x10000) == 0)))
        {
          frame.slot_40 = 1;
          state = sceUtilityGetSystemParamInt_004771d0(9, &frame.slot_40);
          status = 0;
          if (state == 0)
          {
            gen_u8_00565200 = frame.slot_40 == 0;
          }
        }
        FUN_00330d40(value);
        if ((frame.slot_38 & 0x20000) == 0)
        {
          value->u32_10 = frame.slot_38;
          value->u8_14 = frame.slot_34;
          value->u8_15 = frame.slot_33;
          if ((frame.slot_34 < 0x40) || (((word = 1, (frame.slot_34 < 0xc0) && ((word = 1, 0x3f < frame.slot_33)))) && ((word = 0, 0xbf < frame.slot_33))))
          {
            word = 1;
          }
        }
        else
        {
          word = 0;
          value->u32_10 = frame.slot_38 & 0x30000;
          value->u8_14 = 0x80;
          value->u8_15 = 0x80;
        }
        FUN_00330d80(value);
        if (word)
        {
          FUN_00329be8();
        }
      }
      FUN_0032f0d4();
    }
    while (value->u8_c == '\0');
  }
  return;
}
